#!/usr/bin/env python3
"""
Team A Medical IoT IDS - FastAPI Version
Converted from TCP socket to HTTP REST API
97.1% Accuracy | Temporal Behavioral Analysis
"""

from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
from typing import Optional
import pickle
import numpy as np
from collections import deque
import uvicorn
import sys
import os

print("="*80)
print("REAL-TIME IDS (FastAPI): 97.1% Accuracy")
print("="*80)

# Load model (using relative path)
model_path = os.path.join(os.path.dirname(__file__), '../models/model_ENHANCED_35features.pkl')
with open(model_path, 'rb') as f:
    d = pickle.load(f)
    model = d['model']
    scaler = d['scaler']
    label_encoder = d['label_encoder']
    print(f"✅ Model loaded: {d['model_name']}")
    print(f"✅ Accuracy: {d['test_accuracy']:.1%}")

print("="*80)

# Sliding window buffers (SAME as your TCP version)
history = {
    'timestamp': deque(maxlen=50),
    'total_packets': deque(maxlen=50),
    'total_bytes': deque(maxlen=50),
    'traffic_concentration': deque(maxlen=50),
    'packet_size_entropy': deque(maxlen=50),
    'connection_rate': deque(maxlen=50),
    'burst_score': deque(maxlen=50)
}

packet_rate_history = deque(maxlen=50)
consecutive_attack_count = 0
last_attack_type = None
CONFIRMATION_THRESHOLD = 3

# YOUR EXACT temporal feature computation (copied from your TCP version)
def extract_features_with_temporal(pkt):
    """EXACT SAME FUNCTION from your TCP version"""
    base = [
        pkt.get('total_packets', 0), pkt.get('total_bytes', 0),
        pkt.get('avg_packet_size', 1000), pkt.get('tcp_udp_ratio', 1.0),
        pkt.get('max_packets_per_device', 0), pkt.get('unique_devices', 1),
        pkt.get('mqtt_ratio', 0.0), pkt.get('large_packet_ratio', 0.0),
        pkt.get('max_sources_per_dest', 0), pkt.get('max_packets_per_dest', 0),
        pkt.get('traffic_concentration', 0.0), pkt.get('max_bytes_per_device', 0),
        pkt.get('small_packet_ratio', 0.0), pkt.get('large_packet_count', 0),
        pkt.get('packet_rate_variance', 0.0), pkt.get('burst_score', 0.0),
        pkt.get('packet_size_entropy', 0.0),
        pkt.get('bidirectional_ratio', 0.0),
        pkt.get('connection_rate', 0.0)
    ]
    
    packet_rate_history.append(base[0])
    
    for key, val in zip(['total_packets', 'total_bytes', 'traffic_concentration', 
                         'packet_size_entropy', 'connection_rate', 'burst_score'],
                        [base[0], base[1], base[10], base[16], base[18], base[15]]):
        history[key].append(val)
    
    # Compute deltas
    deltas = []
    for key in ['total_packets', 'total_bytes', 'traffic_concentration', 
                'packet_size_entropy', 'connection_rate']:
        if len(history[key]) > 1:
            deltas.append(history[key][-1] - history[key][-2])
        else:
            deltas.append(0.0)
    
    # Compute rolling statistics
    rolling = []
    window = min(30, len(history['total_packets']))
    
    for key in ['total_packets', 'burst_score', 'packet_size_entropy']:
        if len(history[key]) >= 5:
            recent = list(history[key])[-window:]
            mean = np.mean(recent)
            std = np.std(recent) if len(recent) > 1 else 0.0
            z = (history[key][-1] - mean) / (std + 1e-6)
            rolling.extend([mean, std, z])
        else:
            rolling.extend([0.0, 0.0, 0.0])
    
    # Compute ratios
    bytes_per_pkt = base[1] / (base[0] + 1)
    entropy_x_conc = base[16] * base[10]
    
    return base + deltas + rolling + [bytes_per_pkt, entropy_x_conc]

# YOUR EXACT confirmation logic (copied from your TCP version)
def classify_with_confirmation(ml_prediction, ml_confidence, consecutive_count):
    """EXACT SAME FUNCTION from your TCP version"""
    if ml_prediction == 'normal':
        return 'normal', ml_confidence
    
    if consecutive_count < CONFIRMATION_THRESHOLD:
        return f'suspected_{ml_prediction}', ml_confidence
    else:
        return ml_prediction, ml_confidence

# ============================================================================
# FastAPI Application
# ============================================================================

app = FastAPI(
    title="Team A Medical IoT IDS",
    description="Real-time intrusion detection with temporal behavioral analysis",
    version="2.0.0-fastapi"
)

# Input model (19 base features from OMNeT++)
class PacketFeatures(BaseModel):
    timestamp: float
    total_packets: int
    total_bytes: int
    avg_packet_size: float
    tcp_udp_ratio: float
    max_packets_per_device: int
    unique_devices: int
    mqtt_ratio: float
    large_packet_ratio: float
    max_sources_per_dest: int
    max_packets_per_dest: int
    traffic_concentration: float
    max_bytes_per_device: int
    small_packet_ratio: float
    large_packet_count: int
    packet_rate_variance: float
    burst_score: float
    packet_size_entropy: float
    bidirectional_ratio: float
    connection_rate: float

@app.get("/")
async def root():
    """Health check"""
    return {
        "status": "online",
        "system": "Team A Medical IoT IDS",
        "model": "Gradient Boosting",
        "accuracy": "97.1%",
        "features": "35 (19 base + 16 temporal)"
    }

@app.get("/health")
async def health():
    """Detailed health check"""
    return {
        "status": "healthy",
        "model_loaded": True,
        "buffer_size": len(history['total_packets']),
        "consecutive_count": consecutive_attack_count,
        "ready": True
    }

@app.post("/predict")
async def predict(features: PacketFeatures):
    """
    Main prediction endpoint
    Receives 19 base features → Returns attack detection
    """
    global consecutive_attack_count, last_attack_type
    
    try:
        # Convert to dict
        pkt = features.dict()
        
        # Extract 35 features (YOUR temporal magic!)
        feature_vector = extract_features_with_temporal(pkt)
        
        # Scale and predict
        scaled = scaler.transform([feature_vector])
        pred = model.predict(scaled)[0]
        proba = model.predict_proba(scaled)[0]
        
        ml_label = label_encoder.inverse_transform([pred])[0]
        ml_conf = float(proba[pred])
        
        # Update consecutive counter
        if ml_label != 'normal':
            if ml_label == last_attack_type:
                consecutive_attack_count += 1
            else:
                consecutive_attack_count = 1
                last_attack_type = ml_label
        else:
            consecutive_attack_count = 0
            last_attack_type = None
        
        # Apply confirmation logic
        final_label, final_conf = classify_with_confirmation(
            ml_label, ml_conf, consecutive_attack_count
        )
        
        # Log to console (like your TCP version)
        if 'suspected' in final_label:
            icon = "⚠️ "
        elif final_label != 'normal':
            icon = "🚨"
        else:
            icon = "✓"
        
        print(f"{pkt['timestamp']:<8.1f} {final_label:<30} {final_conf:>5.0%} {pkt['total_packets']:>5} {consecutive_attack_count:>5}  {icon}")
        
        # Return prediction
        return {
            "timestamp": pkt['timestamp'],
            "detection": final_label,
            "confidence": final_conf,
            "state": "confirmed" if consecutive_attack_count >= CONFIRMATION_THRESHOLD else "suspected" if consecutive_attack_count > 0 else "normal",
            "consecutive_count": consecutive_attack_count,
            "packets": pkt['total_packets']
        }
        
    except Exception as e:
        raise HTTPException(status_code=500, detail=f"Prediction failed: {str(e)}")

@app.post("/reset")
async def reset():
    """Reset buffers (useful for new simulation)"""
    global consecutive_attack_count, last_attack_type
    
    for key in history:
        history[key].clear()
    packet_rate_history.clear()
    consecutive_attack_count = 0
    last_attack_type = None
    
    return {"status": "reset", "message": "All buffers cleared"}

# ============================================================================
# Run Server
# ============================================================================

if __name__ == "__main__":
    print("\n🚀 Starting FastAPI server on http://0.0.0.0:8000")
    print("📚 API docs: http://localhost:8000/docs")
    print("="*80 + "\n")
    
    uvicorn.run(
        app,
        host="0.0.0.0",
        port=8000,
        log_level="info"
    )