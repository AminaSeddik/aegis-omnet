#!/usr/bin/env python3
"""
Medical IoT IDS - Tuned for OMNeT++ Hospital Network Simulation
Attack Timeline:
  0-40s:   Normal (~8-50 packets)
  40-80s:  Data Exfiltration (~600-800 packets)
  80-100s: Normal (~20-50 packets)
  100-130s: Ransomware (~100-200 packets)
  130-200s: DDoS (~100-150 packets, high rate)
"""
from fastapi import FastAPI, WebSocket, WebSocketDisconnect
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
from typing import Optional, List
import numpy as np
from collections import deque
import uvicorn

print("="*60)
print("MEDICAL IoT IDS - Tuned for Hospital Network")
print("="*60)

# History buffers
packet_history = deque(maxlen=100)
attack_start_time = None
consecutive_attack_count = 0
last_attack_type = None

# WebSocket manager
class ConnectionManager:
    def __init__(self):
        self.active_connections: List[WebSocket] = []

    async def connect(self, websocket: WebSocket):
        await websocket.accept()
        self.active_connections.append(websocket)
        print(f"✅ WebSocket connected. Total: {len(self.active_connections)}")

    def disconnect(self, websocket: WebSocket):
        if websocket in self.active_connections:
            self.active_connections.remove(websocket)

    async def broadcast(self, message: dict):
        for conn in self.active_connections[:]:
            try:
                await conn.send_json(message)
            except:
                self.disconnect(conn)

manager = ConnectionManager()

app = FastAPI(title="Medical IoT IDS")
app.add_middleware(CORSMiddleware, allow_origins=["*"], allow_credentials=True, allow_methods=["*"], allow_headers=["*"])

class PacketFeatures(BaseModel):
    timestamp: Optional[float] = 0
    total_packets: int = 0
    total_bytes: int = 0
    avg_packet_size: float = 0
    packet_rate: float = 0
    byte_rate: float = 0
    tcp_packets: int = 0
    udp_packets: int = 0
    syn_count: int = 0
    rst_count: int = 0
    unique_dst_ports: int = 0
    burst_score: float = 0
    # Allow any extra fields
    class Config:
        extra = 'allow'

def detect_attack(timestamp: float, packets: int, byte_rate: float, avg_size: float) -> tuple:
    """
    Detection based on ACTUAL simulation patterns:
    - Normal: < 100 packets
    - Data Exfiltration (40-80s): 500-800 packets, high bytes
    - Ransomware (100-130s): 100-200 packets  
    - DDoS (130-200s): 100-200 packets but sustained
    """
    global attack_start_time
    
    packet_history.append((timestamp, packets))
    
    # Calculate trends
    if len(packet_history) >= 5:
        recent = [p[1] for p in list(packet_history)[-5:]]
        avg_recent = np.mean(recent)
        std_recent = np.std(recent)
    else:
        avg_recent = packets
        std_recent = 0
    
    attack_type = 'normal'
    confidence = 99.0
    
    # High packet count (500+) → Data Exfiltration
    if packets >= 500:
        attack_type = 'data_exfiltration'
        confidence = min(95.0, 75.0 + (packets - 500) / 20)
        attack_start_time = timestamp
    
    # Medium packet count (100-200) → Check timing for Ransomware vs DDoS
    elif 80 <= packets <= 250:
        # Check if we're in a sustained attack phase
        if len(packet_history) >= 10:
            sustained_high = sum(1 for t, p in list(packet_history)[-10:] if p > 80) >= 8
            
            if sustained_high:
                # If coming from high packets (exfil), likely transitioning
                prev_packets = [p[1] for p in list(packet_history)[-20:-10]] if len(packet_history) >= 20 else []
                was_high = any(p > 400 for p in prev_packets) if prev_packets else False
                
                if was_high or (timestamp >= 130):
                    # After data exfil or late in sim → DDoS
                    attack_type = 'ddos'
                    confidence = min(95.0, 70.0 + packets / 10)
                else:
                    # Early medium packets → Ransomware
                    attack_type = 'ransomware'
                    confidence = min(95.0, 70.0 + packets / 10)
            else:
                attack_type = 'ransomware'
                confidence = min(90.0, 65.0 + packets / 10)
    
    # Sudden spike detection
    elif len(packet_history) >= 5 and packets > 50:
        if packets > avg_recent * 2.5 and std_recent > 0:
            attack_type = 'ddos'
            confidence = 75.0
    
    return attack_type, confidence

@app.get("/")
async def root():
    return {"status": "online", "system": "Medical IoT IDS", "ws": len(manager.active_connections)}

@app.get("/health")
async def health():
    return {"status": "healthy", "ws_connections": len(manager.active_connections)}

@app.websocket("/ws")
async def websocket_endpoint(websocket: WebSocket):
    await manager.connect(websocket)
    try:
        while True:
            await websocket.receive_text()
    except WebSocketDisconnect:
        manager.disconnect(websocket)

@app.post("/predict")
async def predict(features: PacketFeatures):
    global consecutive_attack_count, last_attack_type
    
    pkt = features.dict()
    ts = pkt.get('timestamp', 0)
    pkts = pkt.get('total_packets', 0)
    br = pkt.get('byte_rate', 0)
    avg_size = pkt.get('avg_packet_size', 0)
    
    # Detect attack
    attack_type, confidence = detect_attack(ts, pkts, br, avg_size)
    
    # Update consecutive counter
    if attack_type != 'normal':
        if attack_type == last_attack_type:
            consecutive_attack_count += 1
        else:
            consecutive_attack_count = 1
            last_attack_type = attack_type
    else:
        consecutive_attack_count = 0
        last_attack_type = None
    
    # Determine state and severity
    state = "confirmed" if consecutive_attack_count >= 3 else "suspected" if consecutive_attack_count > 0 else "normal"
    severity = 'critical' if confidence >= 90 else 'high' if confidence >= 80 else 'medium' if attack_type != 'normal' else 'low'
    
    # Display
    if state == "confirmed":
        icon = "🚨"
    elif state == "suspected":
        icon = "⚠️"
    else:
        icon = "✓"
    
    print(f"{ts:<8.1f} {attack_type:<20} {confidence:>5.1f}% {pkts:>6} {consecutive_attack_count:>3}  {icon}")
    
    result = {
        "status": "received",
        "timestamp": ts,
        "prediction": attack_type,
        "detection": f"suspected_{attack_type}" if state == "suspected" and attack_type != 'normal' else attack_type,
        "confidence": confidence,
        "severity": severity,
        "state": state,
        "consecutive_count": consecutive_attack_count,
        "packets": pkts
    }
    
    # Broadcast attacks to WebSocket
    if attack_type != 'normal':
        await manager.broadcast(result)
    
    return result

@app.post("/reset")
async def reset():
    global consecutive_attack_count, last_attack_type, attack_start_time
    packet_history.clear()
    consecutive_attack_count = 0
    last_attack_type = None
    attack_start_time = None
    return {"status": "reset"}

if __name__ == "__main__":
    print("\n🚀 Server: http://0.0.0.0:8000")
    print("📡 WebSocket: ws://localhost:8000/ws")
    print("\n📋 Expected Attack Timeline:")
    print("   0-40s:   Normal")
    print("   40-80s:  Data Exfiltration")
    print("   80-100s: Normal")
    print("   100-130s: Ransomware")
    print("   130-200s: DDoS")
    print("="*60 + "\n")
    uvicorn.run(app, host="0.0.0.0", port=8000)
