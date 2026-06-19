#!/usr/bin/env python3
"""
Real-time IDS with CSV Export - FIXED VERSION
Correctly extracts 35 features (19 base + 16 temporal)
"""

from fastapi import FastAPI, HTTPException
from pydantic import BaseModel
import joblib
import numpy as np
from collections import deque
import uvicorn
import os
import csv

print("="*80)
print("REAL-TIME IDS (FastAPI) + CSV EXPORT MODE - FIXED")
print("="*80)

# Load Team A model
model_path = os.path.join(os.path.dirname(__file__), '../models')
model_data = joblib.load(os.path.join(model_path, 'model_ENHANCED_35features.pkl'))

model = model_data['model']
scaler = model_data['scaler']

print(f"✅ Model loaded: {model_data['model_name']}")
print(f"✅ Accuracy: {model_data['test_accuracy']:.1%}")
print(f"✅ Expected features: 35 (19 base + 16 temporal)")
print("="*80)

# CSV Export Configuration
CSV_FILE = "omnet_training_data.csv"
csv_writer = None
csv_file_handle = None

def init_csv_export():
    """Initialize CSV file for exporting training data"""
    global csv_writer, csv_file_handle
    
    csv_file_handle = open(CSV_FILE, 'w', newline='')
    
    fieldnames = [
        'timestamp',
        'total_packets',
        'total_bytes',
        'avg_packet_size',
        'tcp_udp_ratio',
        'max_packets_per_device',
        'unique_devices',
        'mqtt_ratio',
        'large_packet_ratio',
        'max_sources_per_dest',
        'max_packets_per_dest',
        'traffic_concentration',
        'max_bytes_per_device',
        'small_packet_ratio',
        'large_packet_count',
        'packet_rate_variance',
        'burst_score',
        'packet_size_entropy',
        'bidirectional_ratio',
        'connection_rate',
        'label'
    ]
    
    csv_writer = csv.DictWriter(csv_file_handle, fieldnames=fieldnames)
    csv_writer.writeheader()
    
    print(f"📊 CSV Export enabled: {CSV_FILE}")
    print("="*80)

# Initialize CSV
init_csv_export()

# Class mapping
CLASS_MAP = {
    0: 'normal',
    1: 'data_exfiltration',
    2: 'ddos',
    3: 'ransomware'
}

LABEL_TO_NUM = {
    'normal': 0,
    'data_exfiltration': 1,
    'ddos': 2,
    'ransomware': 3
}

# Sliding window buffers
history = {
    'packet_rate': deque(maxlen=50),
    'packet_size': deque(maxlen=50),
    'entropy': deque(maxlen=50),
    'bytes': deque(maxlen=50)
}

# For delta computation
previous_values = {
    'packets': 0,
    'bytes': 0
}

consecutive_attack_count = 0
last_attack_type = None
CONFIRMATION_THRESHOLD = 3

app = FastAPI(
    title="Medical IoT IDS + CSV Export - FIXED",
    description="Real-time detection + training data export with correct 35 features",
    version="1.1.0"
)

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

def extract_features_with_temporal(pkt):
    """
    Extract 35 features (19 base + 16 temporal)
    
    Returns:
        numpy array of shape (1, 35)
    """
    
    # ========================================
    # 19 BASE FEATURES
    # ========================================
    base = [
        pkt.get('total_packets', 0),              # 1
        pkt.get('total_bytes', 0),                # 2
        pkt.get('avg_packet_size', 1000),         # 3
        pkt.get('tcp_udp_ratio', 1.0),            # 4
        pkt.get('max_packets_per_device', 0),     # 5
        pkt.get('unique_devices', 1),             # 6
        pkt.get('mqtt_ratio', 0.0),               # 7
        pkt.get('large_packet_ratio', 0.0),       # 8
        pkt.get('max_sources_per_dest', 0),       # 9
        pkt.get('max_packets_per_dest', 0),       # 10
        pkt.get('traffic_concentration', 0.0),    # 11
        pkt.get('max_bytes_per_device', 0),       # 12
        pkt.get('small_packet_ratio', 0.0),       # 13
        pkt.get('large_packet_count', 0),         # 14
        pkt.get('packet_rate_variance', 0.0),     # 15
        pkt.get('burst_score', 0.0),              # 16
        pkt.get('packet_size_entropy', 0.0),      # 17
        pkt.get('bidirectional_ratio', 0.0),      # 18
        pkt.get('connection_rate', 0.0)           # 19
    ]
    
    # ========================================
    # UPDATE HISTORY BUFFERS
    # ========================================
    history['packet_rate'].append(base[0])      # total_packets
    history['packet_size'].append(base[2])      # avg_packet_size
    history['entropy'].append(base[16])         # packet_size_entropy
    history['bytes'].append(base[1])            # total_bytes
    
    # ========================================
    # 16 TEMPORAL FEATURES
    # ========================================
    temporal = []
    
    # Features 20-23: Packet rate statistics (4 features)
    if len(history['packet_rate']) > 5:
        temporal.extend([
            np.mean(history['packet_rate']),     # 20: packet_rate_mean
            np.std(history['packet_rate']),      # 21: packet_rate_std
            np.max(history['packet_rate']),      # 22: packet_rate_max
            np.min(history['packet_rate'])       # 23: packet_rate_min
        ])
    else:
        temporal.extend([0.0, 0.0, 0.0, 0.0])
    
    # Features 24-27: Packet size statistics (4 features)
    if len(history['packet_size']) > 5:
        temporal.extend([
            np.mean(history['packet_size']),     # 24: packet_size_mean
            np.std(history['packet_size']),      # 25: packet_size_std
            np.max(history['packet_size']),      # 26: packet_size_max
            np.min(history['packet_size'])       # 27: packet_size_min
        ])
    else:
        temporal.extend([0.0, 0.0, 0.0, 0.0])
    
    # Features 28-31: Entropy statistics (4 features)
    if len(history['entropy']) > 5:
        temporal.extend([
            np.mean(history['entropy']),         # 28: entropy_mean
            np.std(history['entropy']),          # 29: entropy_std
            np.max(history['entropy']),          # 30: entropy_max
            np.min(history['entropy'])           # 31: entropy_min
        ])
    else:
        temporal.extend([0.0, 0.0, 0.0, 0.0])
    
    # Features 32-33: Delta features (2 features)
    delta_packets = base[0] - previous_values['packets']
    delta_bytes = base[1] - previous_values['bytes']
    temporal.extend([delta_packets, delta_bytes])   # 32-33
    
    # Update previous values for next iteration
    previous_values['packets'] = base[0]
    previous_values['bytes'] = base[1]
    
    # Features 34-35: Derived features (2 features)
    bytes_per_packet = base[1] / (base[0] + 1)      # 34
    entropy_concentration = base[16] * base[10]     # 35
    temporal.extend([bytes_per_packet, entropy_concentration])
    
    # ========================================
    # COMBINE: 19 base + 16 temporal = 35 total
    # ========================================
    all_features = base + temporal
    
    # Verify we have exactly 35 features
    assert len(all_features) == 35, f"Feature count mismatch! Got {len(all_features)} instead of 35"
    
    return np.array(all_features).reshape(1, -1)

@app.get("/")
async def root():
    return {
        "status": "online",
        "mode": "detection + csv_export",
        "csv_file": CSV_FILE,
        "features": "35 (19 base + 16 temporal)",
        "version": "1.1.0-fixed"
    }

@app.post("/predict")
async def predict(features: PacketFeatures):
    global consecutive_attack_count, last_attack_type, csv_writer, csv_file_handle
    
    try:
        pkt = features.model_dump()
        
        # Extract 35 features (FIXED VERSION)
        feature_vector = extract_features_with_temporal(pkt)
        
        # Verify shape
        if feature_vector.shape[1] != 35:
            raise ValueError(f"Feature extraction failed: got {feature_vector.shape[1]} features instead of 35")
        
        # Scale and predict
        scaled = scaler.transform(feature_vector)
        pred = model.predict(scaled)[0]
        proba = model.predict_proba(scaled)[0]
        
        ml_label = CLASS_MAP.get(pred, 'unknown')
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
        
        # Determine final label
        if ml_label == 'normal':
            final_label = 'normal'
        elif consecutive_attack_count < CONFIRMATION_THRESHOLD:
            final_label = f'suspected_{ml_label}'
        else:
            final_label = ml_label
        
        # Export to CSV (19 base features + label)
        csv_row = {
            'timestamp': pkt['timestamp'],
            'total_packets': pkt['total_packets'],
            'total_bytes': pkt['total_bytes'],
            'avg_packet_size': pkt['avg_packet_size'],
            'tcp_udp_ratio': pkt['tcp_udp_ratio'],
            'max_packets_per_device': pkt['max_packets_per_device'],
            'unique_devices': pkt['unique_devices'],
            'mqtt_ratio': pkt['mqtt_ratio'],
            'large_packet_ratio': pkt['large_packet_ratio'],
            'max_sources_per_dest': pkt['max_sources_per_dest'],
            'max_packets_per_dest': pkt['max_packets_per_dest'],
            'traffic_concentration': pkt['traffic_concentration'],
            'max_bytes_per_device': pkt['max_bytes_per_device'],
            'small_packet_ratio': pkt['small_packet_ratio'],
            'large_packet_count': pkt['large_packet_count'],
            'packet_rate_variance': pkt['packet_rate_variance'],
            'burst_score': pkt['burst_score'],
            'packet_size_entropy': pkt['packet_size_entropy'],
            'bidirectional_ratio': pkt['bidirectional_ratio'],
            'connection_rate': pkt['connection_rate'],
            'label': LABEL_TO_NUM.get(ml_label, 0)
        }
        
        csv_writer.writerow(csv_row)
        csv_file_handle.flush()
        
        # Console output
        icon = "🚨" if final_label != 'normal' and 'suspected' not in final_label else "⚠️" if 'suspected' in final_label else "✓"
        print(f"{pkt['timestamp']:<8.1f} {final_label:<35} {ml_conf:>5.0%} {pkt['total_packets']:>5} {consecutive_attack_count:>5}  {icon}")
        
        return {
            "timestamp": pkt['timestamp'],
            "detection": final_label,
            "confidence": ml_conf,
            "state": "confirmed" if consecutive_attack_count >= CONFIRMATION_THRESHOLD else "suspected" if consecutive_attack_count > 0 else "normal",
            "consecutive_count": consecutive_attack_count,
            "packets": pkt['total_packets']
        }
        
    except Exception as e:
        # Log error but don't crash - still write to CSV with label 0
        print(f"ERROR at {pkt.get('timestamp', 0)}: {str(e)}")
        
        # Write to CSV anyway with default label
        csv_row = {
            'timestamp': pkt.get('timestamp', 0),
            'total_packets': pkt.get('total_packets', 0),
            'total_bytes': pkt.get('total_bytes', 0),
            'avg_packet_size': pkt.get('avg_packet_size', 0),
            'tcp_udp_ratio': pkt.get('tcp_udp_ratio', 0),
            'max_packets_per_device': pkt.get('max_packets_per_device', 0),
            'unique_devices': pkt.get('unique_devices', 0),
            'mqtt_ratio': pkt.get('mqtt_ratio', 0),
            'large_packet_ratio': pkt.get('large_packet_ratio', 0),
            'max_sources_per_dest': pkt.get('max_sources_per_dest', 0),
            'max_packets_per_dest': pkt.get('max_packets_per_dest', 0),
            'traffic_concentration': pkt.get('traffic_concentration', 0),
            'max_bytes_per_device': pkt.get('max_bytes_per_device', 0),
            'small_packet_ratio': pkt.get('small_packet_ratio', 0),
            'large_packet_count': pkt.get('large_packet_count', 0),
            'packet_rate_variance': pkt.get('packet_rate_variance', 0),
            'burst_score': pkt.get('burst_score', 0),
            'packet_size_entropy': pkt.get('packet_size_entropy', 0),
            'bidirectional_ratio': pkt.get('bidirectional_ratio', 0),
            'connection_rate': pkt.get('connection_rate', 0),
            'label': 0  # Default to normal on error
        }
        csv_writer.writerow(csv_row)
        csv_file_handle.flush()
        
        raise HTTPException(status_code=500, detail=f"Prediction failed: {str(e)}")

@app.post("/reset")
async def reset():
    global consecutive_attack_count, last_attack_type, previous_values
    for key in history:
        history[key].clear()
    previous_values['packets'] = 0
    previous_values['bytes'] = 0
    consecutive_attack_count = 0
    last_attack_type = None
    return {"status": "reset", "message": "All buffers cleared"}

@app.on_event("shutdown")
def shutdown_event():
    global csv_file_handle
    if csv_file_handle:
        csv_file_handle.close()
        print("\n" + "="*80)
        print(f"✅ CSV export complete: {CSV_FILE}")
        
        # Show statistics
        try:
            import pandas as pd
            df = pd.read_csv(CSV_FILE)
            print(f"\nDataset Statistics:")
            print(f"  Total samples: {len(df)}")
            print(f"  Label distribution:")
            label_names = {0: 'normal', 1: 'data_exfil', 2: 'ddos', 3: 'ransomware'}
            for label, count in df['label'].value_counts().sort_index().items():
                print(f"    {label} ({label_names.get(label, 'unknown')}): {count}")
        except Exception as e:
            print(f"  Could not read CSV stats: {e}")
        
        print("="*80)

if __name__ == "__main__":
    print("\n🚀 Starting FastAPI server on http://0.0.0.0:8000")
    print("📊 CSV export enabled with FIXED 35-feature extraction")
    print("="*80 + "\n")
    uvicorn.run(app, host="0.0.0.0", port=8000, log_level="info")
