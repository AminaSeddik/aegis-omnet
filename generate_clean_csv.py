import re
import os
from datetime import datetime

# Read debug file
debug_file = "/tmp/packet_debug_v7.txt"
output_dir = "dataset_final"
os.makedirs(output_dir, exist_ok=True)

timestamp = datetime.now().strftime("%Y%m%d_%H%M%S")
csv_file = f"{output_dir}/aegis_clean_{timestamp}.csv"

# Header
header = "timestamp,label,pkt_count,proto_tcp,proto_udp,proto_icmp,proto_mqtt,proto_arp,proto_other,mqtt_publish,mqtt_connect"

# Parse the debug file
# Format: t=1 pkt=2032367 tcp=0 udp=0 icmp=0 arp=0 mqtt=0 mqtt_pub=0 mqtt_con=0 other=2032367

rows = []
current_label = "Unknown"

# We need to correlate with which config was run
# For now, let's just parse what we have and show the structure

with open(debug_file, 'r') as f:
    for line in f:
        if line.startswith('t='):
            # Parse: t=1 pkt=2032367 tcp=0 udp=0 icmp=0 arp=0 mqtt=0 mqtt_pub=0 mqtt_con=0 other=36080
            match = re.match(r't=(\d+)\s+pkt=(\d+)\s+tcp=(\d+)\s+udp=(\d+)\s+icmp=(\d+)\s+arp=(\d+)\s+mqtt=(\d+)\s+mqtt_pub=(\d+)\s+mqtt_con=(\d+)\s+other=(\d+)', line)
            if match:
                t, pkt, tcp, udp, icmp, arp, mqtt, mqtt_pub, mqtt_con, other = match.groups()
                rows.append(f"{t},{pkt},{tcp},{udp},{icmp},{arp},{mqtt},{mqtt_pub},{mqtt_con},{other}")

print(f"Parsed {len(rows)} data points")
print("\nSample rows:")
for row in rows[:10]:
    print(row)

# Save
with open(csv_file, 'w') as f:
    f.write("timestamp,pkt_count,proto_tcp,proto_udp,proto_icmp,proto_arp,proto_mqtt,mqtt_publish,mqtt_connect,proto_other\n")
    for row in rows:
        f.write(row + "\n")

print(f"\n✅ Saved to {csv_file}")
print(f"Total rows: {len(rows)}")
