#!/usr/bin/env python3
"""
RUN THIS ON WINDOWS (VS Code) - Has 128GB RAM
Extracts Phase 2 REALISTIC features properly
"""
import pandas as pd
import numpy as np
from collections import defaultdict
import os

# CHANGE THIS PATH to your Windows path
VEC_FILE = r"C:\Users\Amina Mazen\Desktop\MedicalIoTNetwork\simulations\results_PHASE2_REALISTIC\General-#0.vec"
OUTPUT_FILE = r"C:\Users\Amina Mazen\Desktop\hospital_PHASE2_REALISTIC.csv"

print("="*70)
print("PHASE 2 REALISTIC - FULL EXTRACTION (Windows)")
print("="*70)

MQTT_SIGNALS = ['mqttConnect', 'mqttConnack', 'mqttPublish', 'mqttPuback', 
                'mqttPubrec', 'mqttPubrel', 'mqttPubcomp', 'mqttSubscribe',
                'mqttSuback', 'mqttUnsubscribe', 'mqttUnsuback', 
                'mqttPingreq', 'mqttPingresp', 'mqttDisconnect']

print(f"\n[1/4] Reading {VEC_FILE}...")
print("      This may take 5-10 minutes for 12GB file...")

vectors = {}
mqtt_vectors = {}
attacker_vectors = {}

# First pass - read vector definitions
with open(VEC_FILE, 'r', encoding='utf-8', errors='ignore') as f:
    for line in f:
        if line.startswith('vector '):
            parts = line.strip().split()
            vid = int(parts[1])
            module = parts[2]
            vname = parts[3] if len(parts) > 3 else ""
            vectors[vid] = {'module': module, 'name': vname}
            
            # Categorize by type
            mod_lower = module.lower()
            if 'attacker_ddos' in mod_lower:
                attacker_vectors[vid] = 'DDoS'
            elif 'attacker_icmp' in mod_lower:
                attacker_vectors[vid] = 'ICMP_Flood'
            elif 'attacker_ransomware' in mod_lower:
                attacker_vectors[vid] = 'Ransomware'
            elif 'attacker_mqtt' in mod_lower:
                attacker_vectors[vid] = 'MQTT_Attack'
            elif 'attacker_arp' in mod_lower:
                attacker_vectors[vid] = 'ARP_Spoofing'
            elif 'compromised' in mod_lower:
                attacker_vectors[vid] = 'Data_Exfiltration'
            
            # MQTT signals
            for sig in MQTT_SIGNALS:
                if sig.lower() in vname.lower():
                    mqtt_vectors[vid] = sig
                    break

print(f"   Vectors: {len(vectors)}")
print(f"   MQTT vectors: {len(mqtt_vectors)}")
print(f"   Attacker vectors: {len(attacker_vectors)}")

print("\n[2/4] Processing data (full pass)...")
data = defaultdict(lambda: {
    'count': 0, 'values': [], 'modules': set(),
    'tcp': 0, 'udp': 0, 'icmp': 0, 'mqtt_proto': 0,
    'DDoS': 0, 'ICMP_Flood': 0, 'Ransomware': 0, 
    'MQTT_Attack': 0, 'ARP_Spoofing': 0, 'Data_Exfiltration': 0,
    'mqttConnect': 0, 'mqttConnack': 0, 'mqttPublish': 0, 'mqttPuback': 0,
    'mqttPubrec': 0, 'mqttPubrel': 0, 'mqttPubcomp': 0, 'mqttSubscribe': 0,
    'mqttSuback': 0, 'mqttUnsubscribe': 0, 'mqttUnsuback': 0,
    'mqttPingreq': 0, 'mqttPingresp': 0, 'mqttDisconnect': 0,
})

count = 0
with open(VEC_FILE, 'r', encoding='utf-8', errors='ignore') as f:
    for line in f:
        if line and line[0].isdigit() and '\t' in line:
            parts = line.strip().split('\t')
            if len(parts) >= 4:
                try:
                    vid = int(parts[0])
                    t = float(parts[2])
                    v = float(parts[3])
                    sec = int(t)
                    
                    if sec > 300 or vid not in vectors:
                        continue
                    
                    mod = vectors[vid]['module']
                    data[sec]['count'] += 1
                    data[sec]['modules'].add(mod)
                    
                    if len(data[sec]['values']) < 500:
                        data[sec]['values'].append(v)
                    
                    # Protocol detection
                    if 'attacker_ICMP' in mod or 'PingApp' in mod:
                        data[sec]['icmp'] += 1
                    elif 'MqttClient' in mod or 'MqttBroker' in mod:
                        data[sec]['mqtt_proto'] += 1
                        data[sec]['tcp'] += 1
                    elif '.tcp' in mod.lower() or 'Tcp' in mod:
                        data[sec]['tcp'] += 1
                    elif '.udp' in mod.lower() or 'Udp' in mod:
                        data[sec]['udp'] += 1
                    
                    # Attack detection
                    if vid in attacker_vectors:
                        data[sec][attacker_vectors[vid]] += 1
                    
                    # MQTT signals
                    if vid in mqtt_vectors:
                        data[sec][mqtt_vectors[vid]] += 1
                    
                    count += 1
                    if count % 10000000 == 0:
                        print(f"      {count//1000000}M records processed...")
                except:
                    pass

print(f"   Total: {count:,} records")

print("\n[3/4] Creating features...")
def entropy(vals):
    if not vals: return 0
    h, _ = np.histogram(vals, bins=10)
    h = h / h.sum() if h.sum() > 0 else h
    h = h[h > 0]
    return -np.sum(h * np.log2(h)) if len(h) > 0 else 0

rows = []
for sec in range(301):
    d = data[sec]
    total = d['count'] if d['count'] > 0 else 1
    
    # Determine label
    attacks = {
        'DDoS': d['DDoS'],
        'ICMP_Flood': d['ICMP_Flood'],
        'Ransomware': d['Ransomware'],
        'MQTT_Attack': d['MQTT_Attack'],
        'ARP_Spoofing': d['ARP_Spoofing'],
        'Data_Exfiltration': d['Data_Exfiltration'],
    }
    max_attack = max(attacks.items(), key=lambda x: x[1])
    label = max_attack[0] if max_attack[1] > 10 else 'Benign'
    
    f = {'window': sec}
    f['pkt_count'] = d['count']
    f['bytes_mean'] = np.mean(d['values']) if d['values'] else 0
    f['bytes_std'] = np.std(d['values']) if len(d['values']) > 1 else 0
    f['entropy'] = entropy(d['values'])
    f['unique_modules'] = len(d['modules'])
    f['proto_tcp'] = d['tcp']
    f['proto_udp'] = d['udp']
    f['proto_icmp'] = d['icmp']
    f['proto_mqtt'] = d['mqtt_proto']
    f['tcp_ratio'] = d['tcp'] / total
    f['udp_ratio'] = d['udp'] / total
    f['icmp_ratio'] = d['icmp'] / total
    f['mqtt_ratio'] = d['mqtt_proto'] / total
    
    for sig in MQTT_SIGNALS:
        f[f'mqtt_{sig.replace("mqtt","").lower()}'] = d[sig]
    
    s5 = [data.get(sec-i, {'count': 0})['count'] for i in range(5)]
    f['pkt_rate_5s_mean'] = np.mean(s5)
    f['pkt_rate_5s_std'] = np.std(s5)
    s10 = [data.get(sec-i, {'count': 0})['count'] for i in range(10)]
    f['pkt_rate_10s_mean'] = np.mean(s10)
    f['pkt_rate_10s_std'] = np.std(s10)
    f['label'] = label
    
    rows.append(f)

df = pd.DataFrame(rows)
df.to_csv(OUTPUT_FILE, index=False)

print("\n[4/4] Done!")
print(f"   Saved: {OUTPUT_FILE}")
print(f"   Samples: {len(df)}")
print(f"\n   Label distribution:")
print(df['label'].value_counts().to_string())

print("\n" + "="*70)
print("NOW COPY THIS FILE TO THE OMNET++ ENVIRONMENT!")
print("="*70)
