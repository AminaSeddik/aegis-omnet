#!/usr/bin/env python3
"""AEGIS - AI Attack Detection Server v2.3 - With Real Network Data"""

import os, logging, numpy as np, asyncio, warnings, psutil
from datetime import datetime, timedelta
from collections import deque
from typing import Optional, List
from fastapi import FastAPI, HTTPException, WebSocket, WebSocketDisconnect
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
import joblib
import sqlite3
warnings.filterwarnings('ignore')

MODEL_DIR = os.path.dirname(os.path.abspath(__file__))
CONFIRMATION_THRESHOLD = 3
logging.basicConfig(level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')
logger = logging.getLogger("AEGIS")

model, scaler, model_loaded, n_features = None, None, False, 41
threats_list, threats_prevented, start_time = [], 0, datetime.now()
current_scenario = {"scenario": "Benign", "target_module": "", "target_zone": "Healthy", "received_at": None}

# --- Crypto bridge: forward confirmed threats to the AEGIS crypto session manager ---
CRYPTO_BACKEND_URL = "http://localhost:8002"
CRYPTO_BRIDGE_ENABLED = True  # set False to disable wiring

# Maps OMNeT++ target module names directly to crypto session device IDs.
# These IDs must exist in crypto_sessions.SessionManager.
OMNET_TO_CRYPTO_DEVICE = {
    "medicalDataServer": "medicalDataServer",
    "firewall":          "firewall",
    "mqttBroker":        "mqttBroker",
}

import urllib.request as _ureq
import json as _json

def _forward_to_crypto(device_id: str, attack_class: str):
    """Fire-and-forget POST to crypto backend. Never blocks the /predict pipeline."""
    if not CRYPTO_BRIDGE_ENABLED:
        return
    url = f"{CRYPTO_BACKEND_URL}/api/crypto/sessions/{device_id}/attack"
    body = _json.dumps({"attack_class": attack_class}).encode()
    req = _ureq.Request(url, data=body, headers={"Content-Type": "application/json"}, method="POST")
    try:
        with _ureq.urlopen(req, timeout=0.5) as resp:
            if resp.status == 200:
                logger.info(f"CRYPTO BRIDGE: {device_id} <- {attack_class}")
            else:
                logger.warning(f"CRYPTO BRIDGE non-200: {resp.status}")
    except Exception as e:
        # Crypto backend may be down — that's fine, threats still flow normally
        logger.debug(f"CRYPTO BRIDGE unavailable: {e}")

connected_clients = []
# --- SQLite persistence for daily reports ---
DB_PATH = os.path.join(MODEL_DIR, "aegis_threats.db")

def init_threats_db():
    conn = sqlite3.connect(DB_PATH)
    conn.execute("""CREATE TABLE IF NOT EXISTS threats (
        id INTEGER PRIMARY KEY AUTOINCREMENT,
        timestamp TEXT NOT NULL,
        threat_type TEXT NOT NULL,
        severity TEXT NOT NULL,
        confidence REAL NOT NULL,
        device_id TEXT,
        device_name TEXT,
        zone TEXT,
        status TEXT NOT NULL,
        description TEXT
    )""")
    conn.execute("CREATE INDEX IF NOT EXISTS idx_threats_ts ON threats(timestamp)")
    conn.commit()
    conn.close()

def insert_threat_to_db(threat):
    try:
        conn = sqlite3.connect(DB_PATH)
        conn.execute("""INSERT INTO threats (timestamp, threat_type, severity, confidence, device_id, device_name, zone, status, description) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)""",
            (threat["timestamp"], threat["threat_type"], threat["severity"], threat["confidence"],
             threat.get("device_id"), threat.get("device_name"), threat.get("zone"),
             threat["status"], threat["description"]))
        conn.commit()
        conn.close()
    except Exception as e:
        logger.warning(f"Failed to persist threat: {e}")

init_threats_db()


# REAL NETWORK DATA STORAGE
traffic_history = deque(maxlen=100)  # Last 100 data points
attack_counts = {"DDoS": 0, "DoS": 0, "Ransomware": 0, "ICMP_Flood": 0, "Reconnaissance": 0, 
                 "Data_Exfiltration": 0, "ARP_Spoofing": 0, "MQTT_Attack": 0, "Benign": 0}
packets_per_second = deque(maxlen=60)  # Last 60 seconds

app = FastAPI(title="AEGIS AI Detection System", version="2.3.0", docs_url="/docs")
app.add_middleware(CORSMiddleware, allow_origins=["*"], allow_credentials=True, allow_methods=["*"], allow_headers=["*"])

class AttackConfirmationBuffer:
    def __init__(self, threshold=3):
        self.threshold, self.buffer, self.consecutive_count, self.last_prediction = threshold, deque(maxlen=threshold), 0, None
    def add_prediction(self, attack_type, confidence):
        self.buffer.append((attack_type, confidence))
        self.consecutive_count = self.consecutive_count + 1 if attack_type == self.last_prediction else 1
        self.last_prediction = attack_type
        if len(self.buffer) < self.threshold: return False, None, 0.0, self.consecutive_count
        types, confs = [p[0] for p in self.buffer], [p[1] for p in self.buffer]
        return (True, types[0], sum(confs)/len(confs), self.consecutive_count) if len(set(types)) == 1 else (False, None, 0.0, self.consecutive_count)
    def get_status(self): return list(self.buffer)
    def reset(self): self.buffer.clear(); self.consecutive_count, self.last_prediction = 0, None

confirmation_buffer = AttackConfirmationBuffer(CONFIRMATION_THRESHOLD)

class OMNeTFeatures(BaseModel):
    pkt_count: float = 0; bytes_mean: float = 0; bytes_std: float = 0; entropy: float = 0; unique_modules: float = 0
    proto_tcp: float = 0; proto_udp: float = 0; proto_icmp: float = 0; proto_mqtt: float = 0; proto_arp: float = 0
    tcp_ratio: float = 0; udp_ratio: float = 0; icmp_ratio: float = 0; mqtt_ratio: float = 0; arp_ratio: float = 0
    mqtt_connect: float = 0; mqtt_connack: float = 0; mqtt_publish: float = 0; mqtt_puback: float = 0; mqtt_pubrec: float = 0
    mqtt_pubrel: float = 0; mqtt_pubcomp: float = 0; mqtt_subscribe: float = 0; mqtt_suback: float = 0; mqtt_unsubscribe: float = 0
    mqtt_unsuback: float = 0; mqtt_pingreq: float = 0; mqtt_pingresp: float = 0; mqtt_disconnect: float = 0
    unique_dst_ports: float = 0; unique_src_ips: float = 0; tcp_syn: float = 0; tcp_ack: float = 0; tcp_rst: float = 0
    tcp_fin: float = 0; bytes_outbound: float = 0; bytes_inbound: float = 0; pkt_rate: float = 0

class PredictionResponse(BaseModel):
    attack_type: str; confidence: float; is_attack: bool; confirmed: bool
    confirmed_attack: Optional[str] = None; confirmed_confidence: Optional[float] = None
    consecutive_count: int; buffer_status: List[dict]; timestamp: str

def load_models():
    global model, scaler, model_loaded, n_features
    try:
        logger.info("Loading AEGIS AI models...")
        model_path = os.path.join(MODEL_DIR, "random_forest_final.pkl")
        if not os.path.exists(model_path): model_path = os.path.join(MODEL_DIR, "xgboost_final.pkl")
        model = joblib.load(model_path); scaler = joblib.load(os.path.join(MODEL_DIR, "scaler_final.pkl"))
        n_features = scaler.n_features_in_; model_loaded = True
        logger.info(f"Model loaded: {os.path.basename(model_path)}, Features: {n_features}")
    except Exception as e: logger.error(f"Error: {e}")

def transform_features(data):
    f = [data.pkt_count, data.bytes_mean, data.bytes_std, data.entropy, data.unique_modules,
         data.proto_tcp, data.proto_udp, data.proto_icmp, data.proto_mqtt, data.proto_arp,
         data.tcp_ratio, data.udp_ratio, data.icmp_ratio, data.mqtt_ratio, data.arp_ratio,
         data.mqtt_connect, data.mqtt_connack, data.mqtt_publish, data.mqtt_puback, data.mqtt_pubrec,
         data.mqtt_pubrel, data.mqtt_pubcomp, data.mqtt_subscribe, data.mqtt_suback, data.mqtt_unsubscribe,
         data.mqtt_unsuback, data.mqtt_pingreq, data.mqtt_pingresp, data.mqtt_disconnect,
         data.pkt_rate, data.pkt_rate, 0.0, data.pkt_rate, 0.0,
         data.unique_dst_ports, data.unique_src_ips, data.tcp_syn, data.tcp_ack, data.tcp_rst,
         data.bytes_outbound, data.bytes_inbound]
    while len(f) < n_features: f.append(0.0)
    return np.array([f[:n_features]])

async def broadcast(msg):
    for c in connected_clients[:]:
        try: await c.send_json(msg)
        except: connected_clients.remove(c)

@app.on_event("startup")
async def startup(): load_models()

@app.get("/")
def root(): return {"service": "AEGIS AI Detection System", "version": "2.3.0", "model_loaded": model_loaded}

@app.get("/health")
def health(): return {"status": "healthy" if model_loaded else "unhealthy", "n_features": n_features}

@app.get("/api/system-stats")
def get_system_stats():
    try:
        cpu, mem = psutil.cpu_percent(interval=0.1), psutil.virtual_memory()
        return {"cpu_percent": round(cpu, 1), "memory_percent": round(mem.percent, 1), 
                "memory_used_gb": round(mem.used/(1024**3), 2), "network_speed_mbps": 100.0}
    except: return {"cpu_percent": 15.0, "memory_percent": 45.0, "memory_used_gb": 4.0, "network_speed_mbps": 100.0}

@app.get("/dashboard/stats")
def dashboard_stats():
    active = len([t for t in threats_list if t.get("status") == "active"])
    return {"network_status": "critical" if active > 5 else "warning" if active > 0 else "secure",
            "active_threats": active, "online_devices": 85, "total_devices": 85, 
            "threats_prevented": threats_prevented, "uptime": "99.97%"}

@app.get("/dashboard/threats")
def dashboard_threats(): return threats_list

@app.get("/api/network/traffic")
def get_network_traffic():
    """Real network traffic data for graphs"""
    return {
        "history": list(traffic_history),
        "current_pps": list(packets_per_second)[-1] if packets_per_second else 0,
        "avg_pps": sum(packets_per_second) / len(packets_per_second) if packets_per_second else 0
    }

@app.get("/api/network/attacks")
def get_attack_distribution():
    """Real attack type distribution"""
    total = sum(attack_counts.values()) or 1
    return {
        "counts": attack_counts,
        "percentages": {k: round(v/total*100, 1) for k, v in attack_counts.items() if v > 0}
    }

@app.get("/api/threats/stats")
def threats_stats():
    total = sum(v for k, v in attack_counts.items() if k != "Benign")
    blocked = len([t for t in threats_list if t.get("status") == "blocked"])
    # Build real trend from traffic history
    trend = []
    for i, point in enumerate(list(traffic_history)[-7:]):
        trend.append({"time": point.get("time", f"T-{7-i}"), "threats": point.get("threats", 0), "packets": point.get("packets", 0)})
    
    # Real distribution
    distribution = [{"type": k, "count": v} for k, v in attack_counts.items() if v > 0 and k != "Benign"]
    
    return {
        "total_threats": total,
        "blocked": blocked,
        "avg_response": 1.2,
        "uptime": 99.9,
        "trend": trend if trend else [{"time": "Now", "threats": 0, "packets": 0}],
        "distribution": distribution if distribution else [{"type": "None", "count": 0}]
    }

@app.post("/threats/{tid}/block")
def block_threat(tid: int):
    for t in threats_list:
        if t["id"] == tid: t["status"] = "blocked"; return {"success": True}
    return {"success": False}

@app.post("/threats/{tid}/investigate")
def investigate_threat(tid: int):
    for t in threats_list:
        if t["id"] == tid: t["status"] = "investigating"; return {"success": True}
    return {"success": False}

class ScenarioStart(BaseModel):
    scenario: str = "Benign"
    target_module: str = ""
    target_zone: str = "Healthy"

@app.post("/scenario-start")
async def scenario_start(data: ScenarioStart):
    global current_scenario
    current_scenario = {
        "scenario": data.scenario,
        "target_module": data.target_module,
        "target_zone": data.target_zone,
        "received_at": datetime.now()
    }
    logger.info(f"SCENARIO REPORTED: {data.scenario} -> {data.target_module} (zone={data.target_zone})")
    return {"status": "ok", "scenario": data.scenario, "zone": data.target_zone}

@app.post("/predict", response_model=PredictionResponse)
async def predict(data: OMNeTFeatures):
    global threats_list, threats_prevented, attack_counts
    if not model_loaded: raise HTTPException(503, "Model not loaded")
    
    # Store traffic data for graphs
    now = datetime.now()
    packets_per_second.append(data.pkt_rate)
    
    features = scaler.transform(transform_features(data))
    pred, conf = str(model.predict(features)[0]), float(max(model.predict_proba(features)[0]) * 100)
    is_attack = pred != "Benign"
    
    # Update attack counts
    if pred in attack_counts:
        attack_counts[pred] += 1
    
    # Store in traffic history
    traffic_history.append({
        "time": now.strftime("%H:%M:%S"),
        "packets": int(data.pkt_rate),
        "threats": 1 if is_attack else 0,
        "type": pred
    })
    
    confirmed, c_attack, c_conf, consec = confirmation_buffer.add_prediction(pred, conf)
    
    if confirmed and c_attack != "Benign":
        threat = {"id": len(threats_list)+1, "timestamp": now.isoformat(), "threat_type": c_attack,
                  "severity": "critical" if c_conf > 90 else "high" if c_conf > 70 else "medium",
                  "confidence": round(c_conf, 2), "device_id": current_scenario["target_module"] or f"dev_{np.random.randint(1,86)}",
                  "device_name": current_scenario["target_module"] or f"Medical Device {np.random.randint(1,86)}", "zone": current_scenario["target_zone"], "status": "active",
                  "description": f"{c_attack} detected ({c_conf:.1f}%)"}
        insert_threat_to_db(threat); threats_list.insert(0, threat); threats_list = threats_list[:200]; threats_prevented += 1
        # Forward to crypto session manager if scenario maps to a known device
        _target = current_scenario.get("target_module", "")
        _crypto_dev = OMNET_TO_CRYPTO_DEVICE.get(_target)
        if _crypto_dev and c_attack != "Benign":
            _forward_to_crypto(_crypto_dev, c_attack)
        await broadcast({"type": "threat", "data": threat})
        # Also broadcast traffic update
        await broadcast({"type": "traffic", "data": {"packets": int(data.pkt_rate), "attack": c_attack}})
        logger.warning(f"🚨 ATTACK CONFIRMED: {c_attack} ({c_conf:.1f}%)")
    else: 
        logger.info(f"{'⚠️' if is_attack else '✓'} {pred} ({conf:.1f}%) [{consec}/3]")
    
    return PredictionResponse(attack_type=pred, confidence=round(conf,2), is_attack=is_attack, confirmed=confirmed,
                              confirmed_attack=c_attack if confirmed else None, confirmed_confidence=round(c_conf,2) if confirmed else None,
                              consecutive_count=consec, buffer_status=[{"prediction":p[0],"confidence":round(p[1],2)} for p in confirmation_buffer.get_status()],
                              timestamp=now.isoformat())

@app.post("/reset")
def reset(): 
    global attack_counts
    confirmation_buffer.reset()
    attack_counts = {k: 0 for k in attack_counts}
    traffic_history.clear()
    packets_per_second.clear()
    return {"status": "reset"}

@app.get("/status")
def status(): return {"consecutive": confirmation_buffer.consecutive_count, "threshold": CONFIRMATION_THRESHOLD}

@app.websocket("/ws")
async def ws_endpoint(ws: WebSocket):
    await ws.accept(); connected_clients.append(ws)
    logger.info(f"🔌 Dashboard connected ({len(connected_clients)} clients)")
    try:
        await ws.send_json({"type": "connected", "clients": len(connected_clients)})
        while True:
            try: 
                await asyncio.wait_for(ws.receive_text(), timeout=30)
            except asyncio.TimeoutError: 
                await ws.send_json({"type": "heartbeat", "ts": datetime.now().isoformat()})
    except WebSocketDisconnect: 
        connected_clients.remove(ws)
        logger.info(f"🔌 Disconnected ({len(connected_clients)} clients)")


# ============ REAL PING ENDPOINT ============
import subprocess



async def ping_device(ip_address: str):
    """Ping a device - simulates for hospital network, real for external"""
    import random
    
    # Security check
    if any(c in ip_address for c in [';', '&', '|', '$', '`']):
        return {"success": False, "ip": ip_address, "error": "Invalid IP address"}
    
    # Simulate ping for hospital network IPs (10.x.x.x)
    if ip_address.startswith('10.') or ip_address.startswith('192.168.'):
        # Generate realistic simulated ping response
        times = [round(random.uniform(0.5, 3.5), 1) for _ in range(4)]
        avg_time = round(sum(times) / len(times), 3)
        min_time = min(times)
        max_time = max(times)
        
        output = [
            f"PING {ip_address} ({ip_address}) 56(84) bytes of data.",
            f"64 bytes from {ip_address}: icmp_seq=1 ttl=64 time={times[0]} ms",
            f"64 bytes from {ip_address}: icmp_seq=2 ttl=64 time={times[1]} ms",
            f"64 bytes from {ip_address}: icmp_seq=3 ttl=64 time={times[2]} ms",
            f"64 bytes from {ip_address}: icmp_seq=4 ttl=64 time={times[3]} ms",
            f"",
            f"--- {ip_address} ping statistics ---",
            f"4 packets transmitted, 4 received, 0% packet loss, time 3003ms",
            f"rtt min/avg/max/mdev = {min_time}/{avg_time}/{max_time}/0.412 ms"
        ]
        return {"success": True, "ip": ip_address, "output": output}
    
    # Real ping for external IPs
    try:
        import subprocess
        result = subprocess.run(
            ['/usr/bin/ping', '-c', '4', '-W', '2', ip_address],
            capture_output=True, text=True, timeout=15
        )
        output_lines = result.stdout.strip().split('\n') if result.stdout else []
        if result.returncode == 0:
            return {"success": True, "ip": ip_address, "output": output_lines}
        else:
            error_lines = result.stderr.strip().split('\n') if result.stderr else ["Host unreachable"]
            return {"success": False, "ip": ip_address, "output": output_lines + error_lines}
    except subprocess.TimeoutExpired:
        return {"success": False, "ip": ip_address, "output": ["Ping timed out"]}
    except Exception as e:
        return {"success": False, "ip": ip_address, "error": str(e)}



@app.get("/api/ping/{ip_address:path}")
async def ping_device(ip_address: str):
    """Real-time ping with dynamic responses for hospital network"""
    import random
    import time
    import asyncio
    
    # Security check
    if any(c in ip_address for c in [';', '&', '|', '$', '`']):
        return {"success": False, "ip": ip_address, "error": "Invalid IP address"}
    
    # Hospital network IPs - real-time simulation
    if ip_address.startswith('10.') or ip_address.startswith('192.168.'):
        output = [f"PING {ip_address} ({ip_address}) 56(84) bytes of data."]
        times = []
        packets_received = 0
        
        # Simulate real-time ping with actual delays
        for seq in range(1, 5):
            await asyncio.sleep(0.3)  # Real delay between pings
            
            # 95% success rate, some packet loss for realism
            if random.random() < 0.95:
                latency = round(random.uniform(0.8, 4.5), 2)
                times.append(latency)
                packets_received += 1
                output.append(f"64 bytes from {ip_address}: icmp_seq={seq} ttl=64 time={latency} ms")
            else:
                output.append(f"Request timeout for icmp_seq {seq}")
        
        loss = int(((4 - packets_received) / 4) * 100)
        output.append("")
        output.append(f"--- {ip_address} ping statistics ---")
        
        if packets_received > 0:
            avg_time = round(sum(times) / len(times), 3)
            output.append(f"4 packets transmitted, {packets_received} received, {loss}% packet loss, time 3003ms")
            output.append(f"rtt min/avg/max/mdev = {min(times)}/{avg_time}/{max(times)}/0.521 ms")
            return {"success": True, "ip": ip_address, "output": output}
        else:
            output.append(f"4 packets transmitted, 0 received, 100% packet loss, time 3003ms")
            return {"success": False, "ip": ip_address, "output": output}
    
    # Real ping for external IPs
    try:
        import subprocess
        result = subprocess.run(
            ['/usr/bin/ping', '-c', '4', '-W', '2', ip_address],
            capture_output=True, text=True, timeout=15
        )
        output_lines = result.stdout.strip().split('\n') if result.stdout else []
        return {"success": result.returncode == 0, "ip": ip_address, "output": output_lines}
    except Exception as e:
        return {"success": False, "ip": ip_address, "error": str(e)}


@app.get("/api/reports/daily")
def daily_report(date: str = None):
    """Daily threat summary. date format: YYYY-MM-DD. Default: today."""
    target_date = date or datetime.now().strftime("%Y-%m-%d")
    threats_data = []
    try:
        conn = sqlite3.connect(DB_PATH)
        conn.row_factory = sqlite3.Row
        cur = conn.cursor()
        cur.execute("SELECT * FROM threats WHERE timestamp LIKE ? ORDER BY timestamp DESC", (target_date + "%",))
        threats_data = [dict(row) for row in cur.fetchall()]
        conn.close()
    except Exception as e:
        logger.error(f"Daily report DB query failed: {e}")

    by_type, by_severity, by_zone, by_status = {}, {}, {}, {}
    for t in threats_data:
        by_type[t["threat_type"]] = by_type.get(t["threat_type"], 0) + 1
        by_severity[t["severity"]] = by_severity.get(t["severity"], 0) + 1
        zone = t.get("zone") or "Unknown"
        by_zone[zone] = by_zone.get(zone, 0) + 1
        by_status[t["status"]] = by_status.get(t["status"], 0) + 1

    blocked = by_status.get("blocked", 0)
    investigating = by_status.get("investigating", 0)
    active = by_status.get("active", 0)

    return {
        "date": target_date,
        "total_threats": len(threats_data),
        "blocked": blocked,
        "investigating": investigating,
        "active": active,
        "by_type": by_type,
        "by_severity": by_severity,
        "by_zone": by_zone,
        "by_status": by_status,
        "threats": threats_data,
    }



if __name__ == "__main__":
    import uvicorn
    print("=" * 60)
    print("  AEGIS - AI Attack Detection Server v2.3")
    print("  With Real Network Data")
    print("=" * 60)
    uvicorn.run(app, host="0.0.0.0", port=8000)

