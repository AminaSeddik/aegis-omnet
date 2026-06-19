#!/usr/bin/env python3
"""
AEGIS - AI Attack Detection Server v2.2
With Dashboard Support & WebSocket Real-time Updates
"""

import os
import logging
import numpy as np
from datetime import datetime
from collections import deque
from typing import Optional, List
from fastapi import FastAPI, HTTPException, WebSocket, WebSocketDisconnect
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
import joblib
import asyncio
import json
import warnings
warnings.filterwarnings('ignore')

MODEL_DIR = os.path.dirname(os.path.abspath(__file__))
CONFIRMATION_THRESHOLD = 3

logging.basicConfig(level=logging.INFO, format='%(asctime)s - %(levelname)s - %(message)s')
logger = logging.getLogger("AEGIS")

# Global state
model = None
scaler = None
model_loaded = False
n_features = 41
threats_list = []
threats_prevented = 0
start_time = datetime.now()

app = FastAPI(
    title="AEGIS AI Detection System",
    description="Healthcare IoT Attack Detection with Dashboard & Real-time Updates",
    version="2.2.0",
    docs_url="/docs",
    redoc_url="/redoc"
)

# CORS for React frontend
app.add_middleware(
    CORSMiddleware,
    allow_origins=["http://localhost:3000", "http://127.0.0.1:3000"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

# WebSocket connections
connected_clients: List[WebSocket] = []

class AttackConfirmationBuffer:
    def __init__(self, threshold=3):
        self.threshold = threshold
        self.buffer = deque(maxlen=threshold)
        self.consecutive_count = 0
        self.last_prediction = None
        
    def add_prediction(self, attack_type: str, confidence: float):
        self.buffer.append((attack_type, confidence))
        if attack_type == self.last_prediction:
            self.consecutive_count += 1
        else:
            self.consecutive_count = 1
            self.last_prediction = attack_type
        if len(self.buffer) < self.threshold:
            return False, None, 0.0, self.consecutive_count
        attack_types = [pred[0] for pred in self.buffer]
        confidences = [pred[1] for pred in self.buffer]
        if len(set(attack_types)) == 1:
            return True, attack_types[0], sum(confidences) / len(confidences), self.consecutive_count
        return False, None, 0.0, self.consecutive_count
    
    def get_status(self):
        return list(self.buffer)
    
    def reset(self):
        self.buffer.clear()
        self.consecutive_count = 0
        self.last_prediction = None

confirmation_buffer = AttackConfirmationBuffer(threshold=CONFIRMATION_THRESHOLD)

class OMNeTFeatures(BaseModel):
    pkt_count: float = 0
    bytes_mean: float = 0
    bytes_std: float = 0
    entropy: float = 0
    unique_modules: float = 0
    proto_tcp: float = 0
    proto_udp: float = 0
    proto_icmp: float = 0
    proto_mqtt: float = 0
    proto_arp: float = 0
    tcp_ratio: float = 0
    udp_ratio: float = 0
    icmp_ratio: float = 0
    mqtt_ratio: float = 0
    arp_ratio: float = 0
    mqtt_connect: float = 0
    mqtt_connack: float = 0
    mqtt_publish: float = 0
    mqtt_puback: float = 0
    mqtt_pubrec: float = 0
    mqtt_pubrel: float = 0
    mqtt_pubcomp: float = 0
    mqtt_subscribe: float = 0
    mqtt_suback: float = 0
    mqtt_unsubscribe: float = 0
    mqtt_unsuback: float = 0
    mqtt_pingreq: float = 0
    mqtt_pingresp: float = 0
    mqtt_disconnect: float = 0
    unique_dst_ports: float = 0
    unique_src_ips: float = 0
    tcp_syn: float = 0
    tcp_ack: float = 0
    tcp_rst: float = 0
    tcp_fin: float = 0
    bytes_outbound: float = 0
    bytes_inbound: float = 0
    pkt_rate: float = 0

class PredictionResponse(BaseModel):
    attack_type: str
    confidence: float
    is_attack: bool
    confirmed: bool
    confirmed_attack: Optional[str] = None
    confirmed_confidence: Optional[float] = None
    consecutive_count: int
    buffer_status: List[dict]
    timestamp: str

def load_models():
    global model, scaler, model_loaded, n_features
    try:
        logger.info("Loading AEGIS AI models...")
        model_path = os.path.join(MODEL_DIR, "random_forest_final.pkl")
        if not os.path.exists(model_path):
            model_path = os.path.join(MODEL_DIR, "xgboost_final.pkl")
        model = joblib.load(model_path)
        logger.info(f"Model loaded: {os.path.basename(model_path)}")
        scaler = joblib.load(os.path.join(MODEL_DIR, "scaler_final.pkl"))
        n_features = scaler.n_features_in_
        logger.info(f"Expected features: {n_features}")
        model_loaded = True
        return True
    except Exception as e:
        logger.error(f"Error: {e}")
        return False

def transform_features(data: OMNeTFeatures) -> np.ndarray:
    features = [
        data.pkt_count, data.bytes_mean, data.bytes_std, data.entropy, data.unique_modules,
        data.proto_tcp, data.proto_udp, data.proto_icmp, data.proto_mqtt, data.proto_arp,
        data.tcp_ratio, data.udp_ratio, data.icmp_ratio, data.mqtt_ratio, data.arp_ratio,
        data.mqtt_connect, data.mqtt_connack, data.mqtt_publish, data.mqtt_puback, data.mqtt_pubrec,
        data.mqtt_pubrel, data.mqtt_pubcomp, data.mqtt_subscribe, data.mqtt_suback, data.mqtt_unsubscribe,
        data.mqtt_unsuback, data.mqtt_pingreq, data.mqtt_pingresp, data.mqtt_disconnect,
        data.pkt_rate, data.pkt_rate, 0.0, data.pkt_rate, 0.0,
        data.unique_dst_ports, data.unique_src_ips, data.tcp_syn, data.tcp_ack, data.tcp_rst,
        data.bytes_outbound, data.bytes_inbound
    ]
    if len(features) < n_features:
        features.extend([0.0] * (n_features - len(features)))
    elif len(features) > n_features:
        features = features[:n_features]
    return np.array([features])

async def broadcast_to_clients(message: dict):
    """Send message to all connected WebSocket clients"""
    for client in connected_clients[:]:
        try:
            await client.send_json(message)
        except:
            connected_clients.remove(client)

@app.on_event("startup")
async def startup():
    load_models()

# ==================== CORE API ====================

@app.get("/")
def root():
    return {
        "service": "AEGIS AI Detection System",
        "version": "2.2.0",
        "model_loaded": model_loaded,
        "confirmation_threshold": CONFIRMATION_THRESHOLD,
        "endpoints": {
            "Interactive Docs": "/docs",
            "Health Check": "/health",
            "Predict (POST)": "/predict",
            "Dashboard Stats": "/dashboard/stats",
            "Active Threats": "/dashboard/threats",
            "WebSocket": "/ws"
        }
    }

@app.get("/health")
async def health():
    return {"status": "healthy" if model_loaded else "unhealthy", "n_features": n_features}

@app.post("/predict", response_model=PredictionResponse)
async def predict(data: OMNeTFeatures):
    global threats_list, threats_prevented
    
    if not model_loaded:
        raise HTTPException(status_code=503, detail="Model not loaded")
    try:
        features = transform_features(data)
        features_scaled = scaler.transform(features)
        prediction = model.predict(features_scaled)
        attack_type = str(prediction[0])
        try:
            proba = model.predict_proba(features_scaled)[0]
            confidence = float(max(proba) * 100)
        except:
            confidence = 95.0
        is_attack = attack_type != "Benign"
        is_confirmed, confirmed_attack, avg_confidence, consec = confirmation_buffer.add_prediction(attack_type, confidence)
        
        # If attack confirmed, add to threats list and broadcast
        if is_confirmed and confirmed_attack != "Benign":
            threat = {
                "id": len(threats_list) + 1,
                "timestamp": datetime.now().isoformat(),
                "threat_type": confirmed_attack,
                "severity": "critical" if avg_confidence > 90 else "high" if avg_confidence > 70 else "medium",
                "confidence": round(avg_confidence, 2),
                "device_id": f"device_{np.random.randint(1, 86)}",
                "device_name": f"Medical Device {np.random.randint(1, 86)}",
                "status": "active",
                "description": f"{confirmed_attack} attack detected with {avg_confidence:.1f}% confidence"
            }
            threats_list.insert(0, threat)
            threats_list = threats_list[:50]  # Keep last 50
            threats_prevented += 1
            
            # Broadcast to dashboard
            await broadcast_to_clients({
                "type": "threat",
                "data": threat
            })
        
        response = PredictionResponse(
            attack_type=attack_type,
            confidence=round(confidence, 2),
            is_attack=is_attack,
            confirmed=is_confirmed,
            confirmed_attack=confirmed_attack if is_confirmed else None,
            confirmed_confidence=round(avg_confidence, 2) if is_confirmed else None,
            consecutive_count=consec,
            buffer_status=[{"prediction": p[0], "confidence": round(p[1], 2)} for p in confirmation_buffer.get_status()],
            timestamp=datetime.now().isoformat()
        )
        
        if is_confirmed:
            if confirmed_attack != "Benign":
                logger.warning(f"🚨 ATTACK CONFIRMED: {confirmed_attack} ({avg_confidence:.1f}%) ✓✓✓")
            else:
                logger.info(f"✅ Benign CONFIRMED ({avg_confidence:.1f}%) ✓✓✓")
        else:
            marker = "⚠️" if is_attack else "✓"
            logger.info(f"{marker} {attack_type} ({confidence:.1f}%) [{consec}/3]")
        return response
    except Exception as e:
        logger.error(f"Error: {e}")
        raise HTTPException(status_code=500, detail=str(e))

@app.post("/reset")
def reset_buffer():
    confirmation_buffer.reset()
    return {"status": "reset", "timestamp": datetime.now().isoformat()}

@app.get("/status")
def get_status():
    return {"consecutive": confirmation_buffer.consecutive_count, "threshold": CONFIRMATION_THRESHOLD,
            "contents": [{"pred": p[0], "conf": round(p[1], 2)} for p in confirmation_buffer.get_status()]}

# ==================== DASHBOARD API ====================

@app.get("/dashboard/stats")
def get_dashboard_stats():
    """Get dashboard statistics for frontend"""
    uptime = datetime.now() - start_time
    hours, remainder = divmod(int(uptime.total_seconds()), 3600)
    minutes, seconds = divmod(remainder, 60)
    
    active_count = len([t for t in threats_list if t.get("status") == "active"])
    
    return {
        "network_status": "critical" if active_count > 5 else "warning" if active_count > 0 else "secure",
        "active_threats": active_count,
        "online_devices": 85,
        "total_devices": 85,
        "threats_prevented": threats_prevented,
        "uptime": f"{hours:02d}:{minutes:02d}:{seconds:02d}",
        "model_loaded": model_loaded,
        "confirmation_threshold": CONFIRMATION_THRESHOLD
    }

@app.get("/dashboard/threats")
def get_dashboard_threats():
    """Get list of threats for frontend"""
    return threats_list

@app.post("/threats/{threat_id}/block")
def block_threat(threat_id: int):
    """Block a threat"""
    global threats_list
    for threat in threats_list:
        if threat["id"] == threat_id:
            threat["status"] = "blocked"
            return {"success": True, "message": f"Threat {threat_id} blocked"}
    raise HTTPException(status_code=404, detail="Threat not found")

@app.post("/threats/{threat_id}/investigate")
def investigate_threat(threat_id: int):
    """Mark threat as investigating"""
    global threats_list
    for threat in threats_list:
        if threat["id"] == threat_id:
            threat["status"] = "investigating"
            return {"success": True, "message": f"Investigating threat {threat_id}"}
    raise HTTPException(status_code=404, detail="Threat not found")

# ==================== WEBSOCKET ====================

@app.websocket("/ws")
async def websocket_endpoint(websocket: WebSocket):
    await websocket.accept()
    connected_clients.append(websocket)
    logger.info(f"🔌 Dashboard connected. Total clients: {len(connected_clients)}")
    
    try:
        # Send initial stats
        await websocket.send_json({
            "type": "connected",
            "data": {"message": "Connected to AEGIS AI Server", "clients": len(connected_clients)}
        })
        
        while True:
            # Keep connection alive and handle incoming messages
            try:
                data = await asyncio.wait_for(websocket.receive_text(), timeout=30.0)
                # Echo or handle commands
                await websocket.send_json({"type": "ack", "data": data})
            except asyncio.TimeoutError:
                # Send heartbeat
                await websocket.send_json({"type": "heartbeat", "timestamp": datetime.now().isoformat()})
    except WebSocketDisconnect:
        connected_clients.remove(websocket)
        logger.info(f"🔌 Dashboard disconnected. Total clients: {len(connected_clients)}")

if __name__ == "__main__":
    import uvicorn
    print("=" * 60)
    print("  AEGIS - AI Attack Detection Server v2.2")
    print("  With Dashboard & WebSocket Support")
    print("=" * 60)
    uvicorn.run(app, host="0.0.0.0", port=8000)

# ==================== DASHBOARD API ====================
from fastapi.middleware.cors import CORSMiddleware

# Add CORS (put this near the top after app = FastAPI(...))
app.add_middleware(
    CORSMiddleware,
    allow_origins=["http://localhost:3000", "http://127.0.0.1:3000"],
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

threats_list = []
threats_prevented = 0

@app.get("/dashboard/stats")
def get_dashboard_stats():
    active_count = len([t for t in threats_list if t.get("status") == "active"])
    return {
        "network_status": "critical" if active_count > 5 else "warning" if active_count > 0 else "secure",
        "active_threats": active_count,
        "online_devices": 85,
        "total_devices": 85,
        "threats_prevented": threats_prevented,
        "uptime": "99.97%"
    }

@app.get("/dashboard/threats")
def get_dashboard_threats():
    return threats_list

@app.post("/threats/{threat_id}/block")
def block_threat(threat_id: int):
    for threat in threats_list:
        if threat["id"] == threat_id:
            threat["status"] = "blocked"
            return {"success": True}
    return {"success": False}

@app.post("/threats/{threat_id}/investigate")
def investigate_threat(threat_id: int):
    for threat in threats_list:
        if threat["id"] == threat_id:
            threat["status"] = "investigating"
            return {"success": True}
    return {"success": False}

# ==================== SYSTEM STATS ====================
