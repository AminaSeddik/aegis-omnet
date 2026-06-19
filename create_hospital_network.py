#!/usr/bin/env python3
"""
Generate 50+ Node Hospital Network Configuration
"""

print("=" * 70)
print("HOSPITAL NETWORK DESIGN - 50+ NODES")
print("=" * 70)

# Network Architecture
network_design = {
    "Wing A - ICU (Intensive Care Unit)": {
        "subnet": "10.1.0.0/24",
        "gateway": "10.1.0.1",
        "devices": [
            ("VentilatorA1", "10.1.0.10", "Critical"),
            ("VentilatorA2", "10.1.0.11", "Critical"),
            ("VentilatorA3", "10.1.0.12", "Critical"),
            ("ECG_MonitorA1", "10.1.0.20", "Critical"),
            ("ECG_MonitorA2", "10.1.0.21", "Critical"),
            ("ECG_MonitorA3", "10.1.0.22", "Critical"),
            ("InfusionPumpA1", "10.1.0.30", "Critical"),
            ("InfusionPumpA2", "10.1.0.31", "Critical"),
            ("InfusionPumpA3", "10.1.0.32", "Critical"),
            ("BloodPressureA1", "10.1.0.40", "Critical"),
            ("BloodPressureA2", "10.1.0.41", "Critical"),
            ("PatientMonitorA1", "10.1.0.50", "Critical"),
            ("PatientMonitorA2", "10.1.0.51", "Critical"),
            ("OxygenSensorA1", "10.1.0.60", "Critical"),
            ("OxygenSensorA2", "10.1.0.61", "Critical"),
        ]
    },
    
    "Wing B - General Ward": {
        "subnet": "10.2.0.0/24",
        "gateway": "10.2.0.1",
        "devices": [
            ("HeartRateB1", "10.2.0.10", "Normal"),
            ("HeartRateB2", "10.2.0.11", "Normal"),
            ("HeartRateB3", "10.2.0.12", "Normal"),
            ("TemperatureB1", "10.2.0.20", "Normal"),
            ("TemperatureB2", "10.2.0.21", "Normal"),
            ("TemperatureB3", "10.2.0.22", "Normal"),
            ("GlucoseMonitorB1", "10.2.0.30", "Normal"),
            ("GlucoseMonitorB2", "10.2.0.31", "Normal"),
            ("BloodPressureB1", "10.2.0.40", "Normal"),
            ("BloodPressureB2", "10.2.0.41", "Normal"),
            ("RespirationB1", "10.2.0.50", "Normal"),
            ("RespirationB2", "10.2.0.51", "Normal"),
        ]
    },
    
    "Wing C - Emergency Room": {
        "subnet": "10.3.0.0/24",
        "gateway": "10.3.0.1",
        "devices": [
            ("ECG_MonitorC1", "10.3.0.10", "Emergency"),
            ("ECG_MonitorC2", "10.3.0.11", "Emergency"),
            ("DefibrilatorC1", "10.3.0.20", "Emergency"),
            ("DefibrilatorC2", "10.3.0.21", "Emergency"),
            ("VitalSignsC1", "10.3.0.30", "Emergency"),
            ("VitalSignsC2", "10.3.0.31", "Emergency"),
            ("OxygenSensorC1", "10.3.0.40", "Emergency"),
            ("InfusionPumpC1", "10.3.0.50", "Emergency"),
            ("PatientMonitorC1", "10.3.0.60", "Emergency"),
            ("PatientMonitorC2", "10.3.0.61", "Emergency"),
        ]
    },
    
    "Data Center": {
        "subnet": "10.100.0.0/24",
        "gateway": "10.100.0.1",
        "devices": [
            ("MQTTBroker", "10.100.0.10", "Server"),
            ("MedicalDataServer", "10.100.0.20", "Server"),
            ("DatabaseServer", "10.100.0.30", "Server"),
            ("BackupServer", "10.100.0.40", "Server"),
            ("AnalyticsServer", "10.100.0.50", "Server"),
            ("AuthenticationServer", "10.100.0.60", "Server"),
            ("LogServer", "10.100.0.70", "Server"),
        ]
    },
    
    "Security Infrastructure": {
        "subnet": "10.200.0.0/24",
        "gateway": "10.200.0.1",
        "devices": [
            ("Firewall", "10.200.0.10", "Security"),
            ("IDS_IPS", "10.200.0.20", "Security"),
            ("SecurityMonitor", "10.200.0.30", "Security"),
        ]
    },
    
    "Attack Nodes": {
        "subnet": "192.168.100.0/24",
        "gateway": "192.168.100.1",
        "devices": [
            ("OutsideAttacker1", "192.168.100.10", "Attacker"),
            ("OutsideAttacker2", "192.168.100.11", "Attacker"),
            ("InsideAttacker1", "10.2.0.200", "Attacker"),  # Compromised device in Ward
            ("InsideAttacker2", "10.3.0.200", "Attacker"),  # Compromised device in ER
        ]
    }
}

# Generate summary
print("\nNETWORK TOPOLOGY SUMMARY")
print("=" * 70)

total_devices = 0
for wing, config in network_design.items():
    print(f"\n{wing}:")
    print(f"  Subnet: {config['subnet']}")
    print(f"  Gateway: {config['gateway']}")
    print(f"  Devices: {len(config['devices'])}")
    total_devices += len(config['devices'])
    for device, ip, priority in config['devices']:
        print(f"    - {device:<25} {ip:<15} [{priority}]")

print(f"\n{'=' * 70}")
print(f"TOTAL DEVICES: {total_devices}")
print(f"Target: 50+")
print(f"Status: {'ACHIEVED' if total_devices >= 50 else 'NEED MORE'}")
print(f"{'=' * 70}")

# Save to file
with open('network_design.txt', 'w') as f:
    f.write("HOSPITAL NETWORK DESIGN\n")
    f.write("=" * 70 + "\n\n")
    for wing, config in network_design.items():
        f.write(f"{wing}\n")
        f.write(f"Subnet: {config['subnet']}\n")
        f.write(f"Gateway: {config['gateway']}\n\n")
        for device, ip, priority in config['devices']:
            f.write(f"{device},{ip},{priority}\n")
        f.write("\n")

print("\nNetwork design saved to: network_design.txt")

# Generate NED file template
print("\nGenerating NED file for expanded network...")
print("This will create: HospitalNetwork.ned")

