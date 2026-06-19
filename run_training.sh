#!/bin/bash
# Run all 8 training configurations and collect labeled data

cd ~/default_workspace/MedicalIoTNetwork/simulations
OUTPUT_DIR=~/default_workspace/MedicalIoTNetwork/python_ai/data
mkdir -p $OUTPUT_DIR

CONFIGS=("Benign" "DDoS" "DoS" "ARP_Spoofing" "MQTT_Attack" "Ransomware" "Reconnaissance" "Data_Exfiltration")

for config in "${CONFIGS[@]}"; do
    echo ""
    echo "============================================"
    echo "Running: $config"
    echo "============================================"
    
    # Start collector server with label
    export ATTACK_LABEL="$config"
    export OUTPUT_FILE="$OUTPUT_DIR/training_${config}.csv"
    python3 ~/default_workspace/MedicalIoTNetwork/python_ai/training_collector.py &
    SERVER_PID=$!
    sleep 2
    
    # Run simulation
    ../out/clang-release/MedicalIoTNetwork -u Cmdenv -c $config -r 0 \
      -n ../src:.:../../inet-4.5.4/src omnetpp_hospital_8CLASS_TRAINING.ini
    
    # Stop server
    kill $SERVER_PID 2>/dev/null
    wait $SERVER_PID 2>/dev/null
    
    echo "Completed: $config"
    wc -l "$OUTPUT_FILE"
done

echo ""
echo "============================================"
echo "Combining all training data..."
echo "============================================"

# Combine all CSVs
head -1 $OUTPUT_DIR/training_Benign.csv > $OUTPUT_DIR/omnetpp_training_8CLASS.csv
for config in "${CONFIGS[@]}"; do
    tail -n +2 $OUTPUT_DIR/training_${config}.csv >> $OUTPUT_DIR/omnetpp_training_8CLASS.csv
done

echo "Final dataset:"
wc -l $OUTPUT_DIR/omnetpp_training_8CLASS.csv
echo ""
echo "Class distribution:"
cut -d',' -f32 $OUTPUT_DIR/omnetpp_training_8CLASS.csv | sort | uniq -c
