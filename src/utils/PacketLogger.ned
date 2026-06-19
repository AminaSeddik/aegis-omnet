//
// Custom Packet Logger for AI Training
// Captures: timestamp, src_ip, dst_ip, src_port, dst_port, protocol, size, mqtt_type
//
package medicaliotnetwork.utils;

simple PacketLogger
{
    parameters:
        string outputFile = default("results/packet_log.csv");
        @display("i=block/sink");
    gates:
        input in;
        output out;
}
