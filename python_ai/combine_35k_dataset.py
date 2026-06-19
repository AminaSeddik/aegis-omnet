#!/usr/bin/env python3
"""
AEGIS - Combine 35K+ Training Data
"""
import pandas as pd
from pathlib import Path
from datetime import datetime

INPUT_DIR = Path("python_ai/data/training_light")
OUTPUT_FILE = Path("python_ai/data/AEGIS_35K_final_training.csv")

def main():
    print("=" * 70)
    print("AEGIS - 35K+ Dataset Combiner")
    print(f"Time: {datetime.now()}")
    print("=" * 70)
    
    csv_files = list(INPUT_DIR.glob("*.csv"))
    print(f"\nFound {len(csv_files)} CSV files")
    
    if not csv_files:
        print("ERROR: No CSV files found!")
        return
    
    all_dfs = []
    class_counts = {}
    
    for f in sorted(csv_files):
        try:
            df = pd.read_csv(f)
            samples = len(df)
            label = df['label'].iloc[0] if 'label' in df.columns else "Unknown"
            class_counts[label] = class_counts.get(label, 0) + samples
            all_dfs.append(df)
            print(f"  ✓ {f.name}: {samples} samples ({label})")
        except Exception as e:
            print(f"  ✗ {f.name}: ERROR - {e}")
    
    print("\nCombining datasets...")
    combined = pd.concat(all_dfs, ignore_index=True)
    
    # Reorder: timestamp first, label last
    cols = combined.columns.tolist()
    if 'timestamp' in cols:
        cols.remove('timestamp')
        cols = ['timestamp'] + cols
    if 'label' in cols:
        cols.remove('label')
        cols = cols + ['label']
    combined = combined[cols]
    
    # Shuffle
    combined = combined.sample(frac=1, random_state=42).reset_index(drop=True)
    
    print(f"Saving to {OUTPUT_FILE}...")
    combined.to_csv(OUTPUT_FILE, index=False)
    
    print("\n" + "=" * 70)
    print("FINAL DATASET SUMMARY")
    print("=" * 70)
    print(f"Total Samples: {len(combined):,}")
    print(f"Features: {len(combined.columns) - 2}")
    print(f"\nClass Distribution:")
    for cls, count in sorted(class_counts.items()):
        pct = count / len(combined) * 100
        print(f"  {cls:20s}: {count:6,} ({pct:5.1f}%)")
    
    print(f"\nOutput: {OUTPUT_FILE}")
    print("\n✅ DATASET READY FOR AI TRAINING!")

if __name__ == "__main__":
    main()
