#!/usr/bin/env python3
import sys
sys.stdout = sys.stderr = open(sys.stdout.fileno(), 'w', buffering=1)
import socket, json, pickle
import pandas as pd
import numpy as np
from collections import deque

print("="*80)
print("REAL-TIME IDS: 97.1% Accuracy | With Suspected/Confirmed States")
print("="*80)

with open('model_ENHANCED_35features.pkl', 'rb') as f:
    d = pickle.load(f)
    model, scaler, label_encoder = d['model'], d['scaler'], d['label_encoder']
    print(f"Model: {d['model_name']}, Accuracy: {d['test_accuracy']:.1%}")
print("="*80)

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

def extract_features_with_temporal(pkt):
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
    
    deltas = []
    for key in ['total_packets', 'total_bytes', 'traffic_concentration', 
                'packet_size_entropy', 'connection_rate']:
        if len(history[key]) > 1:
            deltas.append(history[key][-1] - history[key][-2])
        else:
            deltas.append(0.0)
    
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
    
    bytes_per_pkt = base[1] / (base[0] + 1)
    entropy_x_conc = base[16] * base[10]
    
    return base + deltas + rolling + [bytes_per_pkt, entropy_x_conc]

prediction_history = deque(maxlen=3)  # Need 3 consecutive for confirmed
last_state = 'normal'
last_time = 0
confirmation_counter = 0

CONFIRMATION_THRESHOLD = 3  # Need 3 consecutive detections

def classify_with_confirmation(ml_prediction, ml_confidence, consecutive_count):
    """
    Require multiple consecutive detections before confirming attack
    """
    
    if ml_prediction == 'normal':
        return 'normal', ml_confidence
    
    # Attack detected
    if consecutive_count < CONFIRMATION_THRESHOLD:
        # SUSPECTED (need more evidence)
        return f'suspected_{ml_prediction}', ml_confidence
    else:
        # CONFIRMED (3+ consecutive detections)
        return ml_prediction, ml_confidence

# Server
sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
sock.bind(('127.0.0.1', 5556))
sock.listen(1)
print("\nListening on port 5556...\n")

conn, addr = sock.accept()
print(f"Connected from {addr}\n")
print(f"{'Time':<8} {'Detection':<30} {'Conf':<6} {'Pkts':<6} {'Count':<6} {'Status'}")
print("-"*95)

buffer = ""
count = 0
attacks = {}
consecutive_attack_count = 0
last_attack_type = None

try:
    while True:
        data = conn.recv(4096).decode('utf-8')
        if not data: break
        buffer += data
        
        while '{' in buffer and '}' in buffer:
            start, end = buffer.index('{'), buffer.index('}', buffer.index('{')) + 1
            try:
                pkt = json.loads(buffer[start:end])
                buffer = buffer[end:]
                count += 1
                
                t = pkt.get('timestamp', 0)
                total_pkts = pkt.get('total_packets', 0)
                
                features = extract_features_with_temporal(pkt)
                
                scaled = scaler.transform([features])
                pred = model.predict(scaled)[0]
                proba = model.predict_proba(scaled)[0]
                
                ml_label = label_encoder.inverse_transform([pred])[0]
                ml_conf = proba[pred]
                
                # Track consecutive detections
                if ml_label != 'normal':
                    if ml_label == last_attack_type:
                        consecutive_attack_count += 1
                    else:
                        consecutive_attack_count = 1
                        last_attack_type = ml_label
                else:
                    consecutive_attack_count = 0
                    last_attack_type = None
                
                # Classify with confirmation requirement
                final_label, final_conf = classify_with_confirmation(
                    ml_label, ml_conf, consecutive_attack_count
                )
                
                if final_label != 'normal':
                    attacks[final_label] = attacks.get(final_label, 0) + 1
                
                # Show state changes or periodic updates
                if final_label != last_state or (count % 50 == 0):
                    if 'suspected' in final_label:
                        icon = "⚠️ "
                    elif final_label != 'normal':
                        icon = "🚨"
                    else:
                        icon = "✓"
                    
                    print(f"{t:<8.1f} {final_label:<30} {final_conf:>5.0%} {total_pkts:>5} {consecutive_attack_count:>5}  {icon}")
                    last_state = final_label
                    last_time = t
                    
            except: continue

except KeyboardInterrupt:
    print(f"\n{'='*95}\nProcessed: {count} packets\nAttacks: {attacks}\n{'='*95}")
finally:
    conn.close()
    sock.close()
