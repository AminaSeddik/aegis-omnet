#!/bin/bash
PROJECT_DIR=~/default_workspace/MedicalIoTNetwork
SIM_DIR=$PROJECT_DIR/simulations
OUTPUT_DIR=$PROJECT_DIR/python_ai/data/training_light
INI_FILE=omnetpp_hospital_9CLASS_TRAINING.ini
COLLECTOR=$PROJECT_DIR/python_ai/training_collector.py

CLASSES=("Benign" "DDoS" "DoS" "ICMP_Flood" "ARP_Spoofing" "MQTT_Attack" "Ransomware" "Reconnaissance" "Data_Exfiltration")
RUNS_PER_CLASS=3
SIM_TIME=100s

echo "============================================================"
echo "  AEGIS - Light Training (~2700 samples)"
echo "============================================================"

mkdir -p $OUTPUT_DIR
cd $SIM_DIR

for CLASS in "${CLASSES[@]}"; do
    echo ""
    echo "=== CLASS: $CLASS ==="
    
    for RUN in $(seq 1 $RUNS_PER_CLASS); do
        OUTPUT_FILE="${OUTPUT_DIR}/training_${CLASS}_run${RUN}.csv"
        echo "[$(date +%H:%M:%S)] $CLASS - Run $RUN/$RUNS_PER_CLASS"
        
        ATTACK_LABEL=$CLASS OUTPUT_FILE=$OUTPUT_FILE /home/opp_env/.venv/bin/python3 $COLLECTOR &
        COLLECTOR_PID=$!
        sleep 2
        
        ../MedicalIoTNetwork -u Cmdenv -c $CLASS \
            -n ".:../src:$HOME/default_workspace/inet-4.5.4/src" \
            -f $INI_FILE \
            --sim-time-limit=$SIM_TIME 2>&1 | tail -2
        
        kill $COLLECTOR_PID 2>/dev/null
        wait $COLLECTOR_PID 2>/dev/null
        
        if [ -f "$OUTPUT_FILE" ]; then
            SAMPLES=$(($(wc -l < "$OUTPUT_FILE") - 1))
            echo "  ✓ $SAMPLES samples"
        else
            echo "  ✗ ERROR!"
        fi
    done
done

echo ""
echo "=== DONE! ==="
