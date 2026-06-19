#!/bin/bash
# =============================================================================
# AEGIS Final Dataset Generator with Timestamps
# =============================================================================

CONFIGS=("Benign" "DDoS" "DoS" "ICMP_Flood" "ARP_Spoofing" "MQTT_Attack" "Ransomware" "Reconnaissance" "Data_Exfiltration")
SIM_TIME=60
OUTPUT_DIR="dataset_final"
CSV_FILE="$OUTPUT_DIR/aegis_dataset_$(date +%Y%m%d_%H%M%S).csv"

mkdir -p $OUTPUT_DIR

# CSV Header with timestamp
echo "timestamp,label,pkt_count,bytes_mean,bytes_std,entropy,unique_modules,proto_tcp,proto_udp,proto_icmp,proto_mqtt,proto_arp,tcp_ratio,udp_ratio,icmp_ratio,mqtt_ratio,arp_ratio,mqtt_connect,mqtt_connack,mqtt_publish,mqtt_puback,mqtt_pubrec,mqtt_pubrel,mqtt_pubcomp,mqtt_subscribe,mqtt_suback,mqtt_unsubscribe,mqtt_unsuback,mqtt_pingreq,mqtt_pingresp,mqtt_disconnect,unique_dst_ports,unique_src_ips,tcp_syn,tcp_ack,tcp_rst,tcp_fin,bytes_outbound,bytes_inbound,pkt_rate" > $CSV_FILE

cd simulations

for config in "${CONFIGS[@]}"; do
    echo "=========================================="
    echo "Running: $config"
    echo "=========================================="
    
    # Run simulation
    ../out/clang-release/MedicalIoTNetwork -u Cmdenv -c $config \
        -n .:../src:$INET_ROOT/src \
        -l $INET_ROOT/src/INET \
        omnetpp_hospital_9CLASS_TRAINING.ini \
        --sim-time-limit=${SIM_TIME}s 2>&1 | grep -E "Event|completed|finish"
    
    # Extract stats from debug file and add to CSV
    if [ -f /tmp/packet_debug_v7.txt ]; then
        # Parse the stats lines and add timestamp + label
        grep "^t=" /tmp/packet_debug_v7.txt | while read line; do
            timestamp=$(echo $line | grep -oP 't=\K[0-9.]+')
            pkt=$(echo $line | grep -oP 'pkt=\K[0-9]+')
            tcp=$(echo $line | grep -oP 'tcp=\K[0-9]+')
            udp=$(echo $line | grep -oP 'udp=\K[0-9]+')
            icmp=$(echo $line | grep -oP 'icmp=\K[0-9]+')
            arp=$(echo $line | grep -oP 'arp=\K[0-9]+')
            mqtt=$(echo $line | grep -oP 'mqtt=\K[0-9]+')
            mqtt_pub=$(echo $line | grep -oP 'mqtt_pub=\K[0-9]+')
            mqtt_con=$(echo $line | grep -oP 'mqtt_con=\K[0-9]+')
            
            echo "$timestamp,$config,$pkt,0,0,0,0,$tcp,$udp,$icmp,$mqtt,$arp,0,0,0,0,0,$mqtt_con,0,$mqtt_pub,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0" >> ../$CSV_FILE
        done
    fi
    
    echo "✅ $config completed"
    echo ""
done

cd ..
echo "=========================================="
echo "Dataset saved to: $CSV_FILE"
echo "=========================================="
wc -l $CSV_FILE
head -5 $CSV_FILE
