#!/usr/bin/env python3
"""
AEGIS IDS v2.0 - AI-Enhanced Guardian for IoT Security
=======================================================
FIXED: Hybrid decision logic now properly uses rules when AI model unavailable
"""

from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel
from typing import Optional, List, Dict, Tuple
import numpy as np
import joblib
import os
from collections import deque
from datetime import datetime
import warnings
warnings.filterwarnings('ignore')

# ==============================================================================
# CONFIGURATION
# ==============================================================================

AI_MODEL_PATH = "/home/opp_env/default_workspace/MedicalIoTNetwork/ai_model_v2/model.pkl"
AI_SCALER_PATH = "/home/opp_env/default_workspace/MedicalIoTNetwork/ai_model_v2/scaler.pkl"
AI_ENCODER_PATH = "/home/opp_env/default_workspace/MedicalIoTNetwork/ai_model_v2/label_encoder.pkl"

AI_FEATURE_ORDER = [
    "pkt_count", "bytes_mean", "bytes_std", "entropy", "unique_modules",
    "proto_tcp", "proto_udp", "proto_icmp", "proto_mqtt",
    "tcp_ratio", "udp_ratio", "icmp_ratio", "mqtt_ratio",
    "mqtt_connect", "mqtt_connack", "mqtt_publish", "mqtt_puback",
    "mqtt_pubrec", "mqtt_pubrel", "mqtt_pubcomp",
    "mqtt_subscribe", "mqtt_suback", "mqtt_unsubscribe", "mqtt_unsuback",
    "mqtt_pingreq", "mqtt_pingresp", "mqtt_disconnect",
    "pkt_rate_5s_mean", "pkt_rate_5s_std", "pkt_rate_10s_mean", "pkt_rate_10s_std"
]

CLASS_LABELS = [
    "ARP_Spoofing", "Benign", "DDoS", "Data_Exfiltration", "DoS",
    "ICMP_Flood", "MQTT_Attack", "Ransomware", "Reconnaissance"
]

ATTACK_SIGNATURES = {
    'ICMP_Flood': {
        'rules': [('icmp_ratio', '>=', 0.5), ('proto_icmp', '>=', 20)],
        'min_rules': 2, 'confidence_boost': 0.4, 'priority': 1,
    },
    'ARP_Spoofing': {
        'rules': [('arp_ratio', '>=', 0.4), ('arp_count', '>=', 10)],
        'min_rules': 2, 'confidence_boost': 0.4, 'priority': 1,
    },
    'MQTT_Attack': {
        'rules': [('mqtt_ratio', '>=', 0.6), ('mqtt_publish', '>=', 20)],
        'min_rules': 2, 'confidence_boost': 0.4, 'priority': 1,
    },
    'Ransomware': {
        'rules': [('tcp_ratio', '>=', 0.9), ('entropy', '>=', 6.5)],
        'min_rules': 2, 'confidence_boost': 0.4, 'priority': 2,
    },
    'Reconnaissance': {
        'rules': [('unique_dst_ports', '>=', 20), ('syn_ratio', '>=', 0.7), ('tcp_ratio', '>=', 0.8)],
        'min_rules': 2, 'confidence_boost': 0.35, 'priority': 2,
    },
    'DDoS': {
        'rules': [('pkt_count', '>=', 100), ('udp_ratio', '>=', 0.7), ('rate', '>=', 10)],
        'min_rules': 2, 'confidence_boost': 0.35, 'priority': 2,
    },
    'Data_Exfiltration': {
        'rules': [('bytes_total', '>=', 80000), ('outbound_ratio', '>=', 0.85), ('entropy', '<', 6.0)],
        'min_rules': 3, 'confidence_boost': 0.35, 'priority': 3,
    },
    'DoS': {
        'rules': [('pkt_count', '>=', 50), ('pkt_count', '<', 100), ('udp_ratio', '>=', 0.5), ('rate', '>=', 5)],
        'min_rules': 3, 'confidence_boost': 0.3, 'priority': 3,
    },
}

app = FastAPI(title="AEGIS IDS v2.0", description="AI-Enhanced Guardian for IoT Security")
app.add_middleware(CORSMiddleware, allow_origins=["*"], allow_methods=["*"], allow_headers=["*"])

class PacketFeatures(BaseModel):
    pkt_count: int = 0
    bytes_total: float = 0
    bytes_mean: float = 0
    bytes_std: float = 0
    bytes_min: float = 0
    bytes_max: float = 0
    entropy: float = 0
    duration: float = 1.0
    rate: float = 0
    proto_tcp: int = 0
    proto_udp: int = 0
    proto_icmp: int = 0
    proto_mqtt: int = 0
    proto_arp: int = 0
    proto_other: int = 0
    tcp_ratio: float = 0
    udp_ratio: float = 0
    icmp_ratio: float = 0
    mqtt_ratio: float = 0
    arp_ratio: float = 0
    tcp_syn: int = 0
    tcp_ack: int = 0
    tcp_rst: int = 0
    tcp_fin: int = 0
    syn_ratio: float = 0
    unique_dst_ports: int = 0
    unique_src_ips: int = 0
    unique_dst_ips: int = 0
    arp_count: int = 0
    bytes_out: float = 0
    bytes_in: float = 0
    outbound_ratio: float = 0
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
    pkt_rate_5s_mean: float = 0
    pkt_rate_5s_std: float = 0
    pkt_rate_10s_mean: float = 0
    pkt_rate_10s_std: float = 0
    unique_modules: int = 0
    timestamp: float = 0

class AegisDetector:
    def __init__(self):
        self.model = None
        self.scaler = None
        self.label_encoder = None
        self.model_loaded = False
        self.consecutive_counts = {label: 0 for label in CLASS_LABELS}
        self.last_prediction = 'Benign'
        self.history = deque(maxlen=100)
        self.total_predictions = 0
        self.attack_counts = {label: 0 for label in CLASS_LABELS}
        self.detection_log = []
        self._load_ai_model()
    
    def _load_ai_model(self):
        print("=" * 60)
        print("🛡️  AEGIS - Loading AI Team's Model...")
        print("=" * 60)
        
        if os.path.exists(AI_MODEL_PATH):
            try:
                self.model = joblib.load(AI_MODEL_PATH)
                print(f"✅ Model loaded: {AI_MODEL_PATH}")
                self.model_loaded = True
            except Exception as e:
                print(f"❌ Model load failed: {e}")
        
        if os.path.exists(AI_SCALER_PATH):
            try:
                self.scaler = joblib.load(AI_SCALER_PATH)
                print(f"✅ Scaler loaded")
            except Exception as e:
                print(f"⚠️ Scaler load failed: {e}")
        
        if os.path.exists(AI_ENCODER_PATH):
            try:
                self.label_encoder = joblib.load(AI_ENCODER_PATH)
                print(f"✅ Label encoder loaded")
            except Exception as e:
                print(f"⚠️ Encoder load failed: {e}")
        
        if not self.model_loaded:
            print("⚠️ Using RULE-BASED detection (AI model unavailable)")
        print("=" * 60)
    
    def _extract_ai_features(self, raw_features: Dict) -> np.ndarray:
        features = [float(raw_features.get(f, 0) or 0) for f in AI_FEATURE_ORDER]
        return np.array(features).reshape(1, -1)
    
    def _evaluate_rule(self, features: Dict, rule: Tuple) -> bool:
        name, op, threshold = rule
        value = features.get(name, 0)
        if op == '>=': return value >= threshold
        if op == '<=': return value <= threshold
        if op == '>': return value > threshold
        if op == '<': return value < threshold
        return False
    
    def _rule_based_detect(self, features: Dict) -> List[Tuple[str, float, int]]:
        matches = []
        for attack, sig in ATTACK_SIGNATURES.items():
            matching = sum(1 for rule in sig['rules'] if self._evaluate_rule(features, rule))
            if matching >= sig['min_rules']:
                confidence = (matching / len(sig['rules'])) * 0.6 + sig['confidence_boost']
                matches.append((attack, min(confidence, 0.95), sig.get('priority', 5)))
        matches.sort(key=lambda x: (x[2], -x[1]))
        return matches
    
    def _ai_model_predict(self, raw_features: Dict) -> Tuple[str, float]:
        if not self.model_loaded:
            return 'Benign', 0.0
        try:
            X = self._extract_ai_features(raw_features)
            if self.scaler:
                X = self.scaler.transform(X)
            pred_idx = self.model.predict(X)[0]
            if hasattr(self.model, 'predict_proba'):
                proba = self.model.predict_proba(X)[0]
                confidence = float(np.max(proba))
            else:
                confidence = 0.85
            if self.label_encoder:
                prediction = self.label_encoder.inverse_transform([pred_idx])[0]
            else:
                prediction = CLASS_LABELS[pred_idx] if pred_idx < len(CLASS_LABELS) else 'Unknown'
            return prediction, confidence
        except Exception as e:
            print(f"⚠️ AI error: {e}")
            return 'Benign', 0.0
    
    def predict(self, raw_features: Dict) -> Dict:
        self.total_predictions += 1
        timestamp = raw_features.get('timestamp', 0)
        self.history.append(raw_features)
        
        # AI Model Prediction
        ml_pred, ml_conf = self._ai_model_predict(raw_features)
        
        # Rule-based Detection
        rule_matches = self._rule_based_detect(raw_features)
        rule_pred = rule_matches[0][0] if rule_matches else None
        rule_conf = rule_matches[0][1] if rule_matches else 0.0
        
        # ===== FIXED HYBRID DECISION =====
        # Priority 1: If AI model loaded and confident, use it
        if self.model_loaded and ml_conf > 0.5 and ml_pred != 'Benign' and ml_conf >= 0.6:
            final_pred = ml_pred
            final_conf = ml_conf
            decision_source = "AI_MODEL"
            # Boost if rules agree
            if rule_pred == ml_pred:
                final_conf = min(final_conf + 0.1, 0.99)
                decision_source = "AI+RULES_AGREE"
        
        # Priority 2: If AI model loaded, both agree on attack
        elif self.model_loaded and ml_conf > 0.5 and ml_pred == rule_pred and ml_pred != 'Benign':
            final_pred = ml_pred
            final_conf = (ml_conf + rule_conf) / 2 + 0.1
            decision_source = "AI+RULES_AGREE"
        
        # Priority 3: Rules detect attack (AI unavailable OR AI missed it)
        elif rule_pred and rule_conf >= 0.5:
            final_pred = rule_pred
            final_conf = rule_conf
            decision_source = "RULES" if not self.model_loaded else "RULES_OVERRIDE"
        
        # Priority 4: AI detects but low confidence
        elif self.model_loaded and ml_conf > 0.5 and ml_pred != 'Benign':
            final_pred = ml_pred
            final_conf = ml_conf
            decision_source = "AI_LOW_CONF"
        
        # Default: Benign
        else:
            final_pred = 'Benign'
            final_conf = max(ml_conf, 0.6) if self.model_loaded else 0.6
            decision_source = "BENIGN"
        
        # Temporal Smoothing
        if final_pred != 'Benign':
            if final_pred == self.last_prediction:
                self.consecutive_counts[final_pred] += 1
            else:
                self.consecutive_counts = {label: 0 for label in CLASS_LABELS}
                self.consecutive_counts[final_pred] = 1
            
            consec = self.consecutive_counts[final_pred]
            if consec >= 3:
                status = 'CONFIRMED'
                final_conf = min(final_conf + 0.05, 0.99)
                self.attack_counts[final_pred] += 1
            else:
                status = 'SUSPECTED'
        else:
            status = 'NORMAL'
            self.consecutive_counts = {label: 0 for label in CLASS_LABELS}
        
        self.last_prediction = final_pred
        
        return {
            'prediction': final_pred,
            'confidence': round(final_conf, 4),
            'status': status,
            'attack_type': final_pred,
            'is_attack': final_pred != 'Benign',
            'consecutive_detections': self.consecutive_counts.get(final_pred, 0),
            'details': {
                'ai_prediction': ml_pred,
                'ai_confidence': round(ml_conf, 4),
                'rule_prediction': rule_pred,
                'rule_confidence': round(rule_conf, 4) if rule_pred else 0,
                'decision_source': decision_source,
                'model_loaded': self.model_loaded,
                'timestamp': timestamp,
            }
        }
    
    def get_stats(self) -> Dict:
        return {
            'total_predictions': self.total_predictions,
            'attack_counts': self.attack_counts,
            'model_loaded': self.model_loaded,
        }

detector = AegisDetector()

@app.post("/predict")
async def predict(features: PacketFeatures):
    data = features.model_dump() if hasattr(features, 'model_dump') else features.dict()
    result = detector.predict(data)
    ts = features.timestamp
    pred = result['prediction']
    conf = result['confidence']
    status = result['status']
    source = result['details']['decision_source']
    icon = "🚨" if status == "CONFIRMED" else "⚠️" if status == "SUSPECTED" else "✓"
    print(f"{ts:>8.1f}s | {pred:<18} | {conf:>6.1%} | {source:<15} | pkts={features.pkt_count:<4} icmp={features.proto_icmp:<3} arp={features.proto_arp:<3} | {icon} {status}")
    return result

@app.get("/health")
async def health():
    return {"status": "healthy", "name": "AEGIS", "version": "2.0", "model_loaded": detector.model_loaded, "attack_types": CLASS_LABELS}

@app.get("/stats")
async def stats():
    return detector.get_stats()

@app.on_event("startup")
async def startup():
    print("\n🛡️" + "=" * 60)
    print("🛡️  AEGIS IDS v2.0 - AI-Enhanced Guardian for IoT Security")
    print("🛡️" + "=" * 60)
    print(f"🛡️  AI Model: {'✅ Loaded (97.34%)' if detector.model_loaded else '⚠️ Rules Only'}")
    print(f"🛡️  Attack Types: {len(CLASS_LABELS)}")
    print("🛡️" + "-" * 60)
    print(f"{'Time':>8} | {'Prediction':<18} | {'Conf':>6} | {'Source':<15} | Features | Status")
    print("-" * 85)

if __name__ == "__main__":
    import uvicorn
    uvicorn.run(app, host="0.0.0.0", port=8000)
