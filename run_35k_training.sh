#!/bin/bash
# =============================================================================
# AEGIS - 35K+ Training Data Collection Script
# =============================================================================

PROJECT_DIR=~/default_workspace/MedicalIoTNetwork
SIM_DIR=$PROJECT_DIR/simulations
OUTPUT_DIR=$PROJECT_DIR/python_ai/data/training_35k
INI_FILE=omnetpp_hospital_9CLASS_TRAINING.ini
COLLECTOR=$PROJECT_DIR/python_ai/training_collector.py

CLASSES=("Benign" "DDoS" "DoS" "ICMP_Flood" "ARP_Spoofing" "MQTT_Attack" "Ransomware" "Reconnaissance" "Data_Exfiltration")
RUNS_PER_CLASS=8

echo "============================================================"
echo "  AEGIS - 35K+ Training Data Collection"
echo "============================================================"
echo "Classes: ${#CLASSES[@]}"
echo "Runs per class: $RUNS_PER_CLASS"
echo "Expected samples: ~$((500 * RUNS_PER_CLASS * ${#CLASSES[@]}))"
echo "============================================================"

mkdir -p $OUTPUT_DIR
cd $SIM_DIR

for CLASS in "${CLASSES[@]}"; do
    echo ""
    echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
    echo "  CLASS: $CLASS"
    echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
    
    for RUN in $(seq 1 $RUNS_PER_CLASS); do
        OUTPUT_FILE="${OUTPUT_DIR}/training_${CLASS}_run${RUN}.csv"
        echo ""
        echo "[$(date +%H:%M:%S)] $CLASS - Run $RUN/$RUNS_PER_CLASS"
        
        # Start collector
        ATTACK_LABEL=$CLASS OUTPUT_FILE=$OUTPUT_FILE /home/opp_env/.venv/bin/python3 $COLLECTOR &
        COLLECTOR_PID=$!
        sleep 3
        
        # Run simulation
        ../MedicalIoTNetwork -u Cmdenv -c $CLASS \
            -n ".:../src:$HOME/default_workspace/inet-4.5.4/src" \
            -f $INI_FILE \
            --sim-time-limit=500s 2>&1 | tail -5
        
        # Stop collector
        kill $COLLECTOR_PID 2>/dev/null
        wait $COLLECTOR_PID 2>/dev/null
        
        # Check result
        if [ -f "$OUTPUT_FILE" ]; then
            SAMPLES=$(wc -l < "$OUTPUT_FILE")
            echo "  ✓ Saved: $((SAMPLES-1)) samples"
        else
            echo "  ✗ ERROR: No output!"
        fi
    done
done

echo ""
echo "============================================================"
echo "  COLLECTION COMPLETE!"
echo "============================================================"
echo "Files:"
ls -la $OUTPUT_DIR/*.csv 2>/dev/null | wc -l
echo "files created in $OUTPUT_DIR"

TOTAL=0
for f in $OUTPUT_DIR/*.csv; do
    [ -f "$f" ] && TOTAL=$((TOTAL + $(wc -l < "$f") - 1))
done
echo "Total samples: $TOTAL"
echo ""
echo "Next: python3 python_ai/combine_35k_dataset.py"
