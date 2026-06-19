#!/usr/bin/env python3
"""
Training Data Collector - Saves raw features from OMNeT++ simulation
Run this INSTEAD of the AI server during training data collection
"""
from fastapi import FastAPI
from pydantic import BaseModel
import csv
import os
from datetime import datetime
import uvicorn

app = FastAPI(title="Training Data Collector")

# Configuration
CURRENT_LABEL = os.environ.get("ATTACK_LABEL", "Unknown")
OUTPUT_FILE = os.environ.get("OUTPUT_FILE", "training_features.csv")

class Features(BaseModel):
    pkt_count: int = 0
    bytes_mean: float = 0
    bytes_std: float = 0
    entropy: float = 0
    unique_modules: int = 0
    proto_tcp: int = 0
    proto_udp: int = 0
    proto_icmp: int = 0
    proto_mqtt: int = 0
    proto_arp: int = 0
    tcp_ratio: float = 0
    udp_ratio: float = 0
    icmp_ratio: float = 0
    mqtt_ratio: float = 0
    arp_ratio: float = 0
    mqtt_connect: int = 0
    mqtt_connack: int = 0
    mqtt_publish: int = 0
    mqtt_puback: int = 0
    mqtt_pubrec: int = 0
    mqtt_pubrel: int = 0
    mqtt_pubcomp: int = 0
    mqtt_subscribe: int = 0
    mqtt_suback: int = 0
    mqtt_unsubscribe: int = 0
    mqtt_unsuback: int = 0
    mqtt_pingreq: int = 0
    mqtt_pingresp: int = 0
    mqtt_disconnect: int = 0
    unique_dst_ports: int = 0
    unique_src_ips: int = 0
    tcp_syn: int = 0
    tcp_ack: int = 0
    tcp_rst: int = 0
    tcp_fin: int = 0
    bytes_outbound: int = 0
    bytes_inbound: int = 0
    pkt_rate: float = 0

# Track if header written
header_written = False

@app.post("/predict")
async def collect_features(features: Features):
    global header_written
    
    # Convert to dict and add label
    data = features.dict()
    data['label'] = CURRENT_LABEL
    data['timestamp'] = datetime.now().isoformat()
    
    # Write to CSV
    file_exists = os.path.exists(OUTPUT_FILE)
    
    with open(OUTPUT_FILE, 'a', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=data.keys())
        if not file_exists or not header_written:
            writer.writeheader()
            header_written = True
        writer.writerow(data)
    
    # Return dummy response (simulation expects this format)
    return {
        "attack_type": "TRAINING_MODE",
        "confidence": 1.0,
        "message": f"Saved sample with label: {CURRENT_LABEL}"
    }

@app.get("/health")
async def health():
    return {"status": "collecting", "label": CURRENT_LABEL, "file": OUTPUT_FILE}

if __name__ == "__main__":
    print(f"[COLLECTOR] Starting with label: {CURRENT_LABEL}")
    print(f"[COLLECTOR] Output file: {OUTPUT_FILE}")
    uvicorn.run(app, host="127.0.0.1", port=8000)
