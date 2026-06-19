#!/bin/bash
# Training Data Collection Script for 8 Attack Types

ATTACKS="Benign DDoS DoS ARP_Spoofing MQTT_Attack Ransomware Reconnaissance Data_Exfiltration"
DATA_DIR="python_ai/data"

# Kill any existing processes
pkill -9 -f python3 2>/dev/null
pkill -9 -f MedicalIoTNetwork 2>/dev/null
sleep 2

# Activate virtual environment
source /home/opp_env/.venv/bin/activate

mkdir -p $DATA_DIR

for ATTACK in $ATTACKS; do
    echo ""
    echo "============================================"
    echo "Collecting: $ATTACK"
    echo "============================================"
    
    # Start collector server
    cd ~/default_workspace/MedicalIoTNetwork/python_ai
    ATTACK_LABEL=$ATTACK python3 training_collector.py &
    COLLECTOR_PID=$!
    sleep 3
    
    # Run simulation
    cd ~/default_workspace/MedicalIoTNetwork/simulations
    ../out/clang-release/MedicalIoTNetwork -u Cmdenv -c $ATTACK -r 0 \
      -n ../src:.:../../inet-4.5.4/src omnetpp_hospital_8CLASS_TRAINING.ini
    
    # Stop collector
    kill $COLLECTOR_PID 2>/dev/null
    sleep 2
    
    # Move and rename output file
    if [ -f ~/default_workspace/MedicalIoTNetwork/python_ai/training_features.csv ]; then
        mv ~/default_workspace/MedicalIoTNetwork/python_ai/training_features.csv \
           ~/default_workspace/MedicalIoTNetwork/$DATA_DIR/training_${ATTACK}.csv
    fi
    
    echo "Results for $ATTACK:"
    wc -l ~/default_workspace/MedicalIoTNetwork/$DATA_DIR/training_${ATTACK}.csv
    head -2 ~/default_workspace/MedicalIoTNetwork/$DATA_DIR/training_${ATTACK}.csv
done

echo ""
echo "============================================"
echo "ALL DONE! Combining files..."
echo "============================================"

cd ~/default_workspace/MedicalIoTNetwork/$DATA_DIR
head -1 training_Benign.csv > combined_training_data.csv
for f in training_*.csv; do
    tail -n +2 "$f" >> combined_training_data.csv
done

echo "Combined file:"
wc -l combined_training_data.csv
echo ""
echo "Label distribution:"
cut -d',' -f39 combined_training_data.csv | sort | uniq -c
