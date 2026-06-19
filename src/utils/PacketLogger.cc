//
// Custom Packet Logger Implementation
//
#include "PacketLogger.h"
#include "inet/transportlayer/tcp_common/TcpHeader_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "../mqtt/common/MqttMessage_m.h"

using namespace inet::tcp;
Define_Module(PacketLogger);

PacketLogger::~PacketLogger()
{
    if (logFile.is_open()) {
        logFile.close();
    }
}

void PacketLogger::initialize()
{
    outputFileName = par("outputFile").stdstringValue();
    
    logFile.open(outputFileName, std::ios::out);
    if (!logFile.is_open()) {
        EV_ERROR << "Failed to open log file: " << outputFileName << endl;
        return;
    }
    
    // Write CSV header
    logFile << "timestamp,src_ip,dst_ip,src_port,dst_port,protocol,packet_size,mqtt_msg_type\n";
    logFile.flush();
    
    EV_INFO << "PacketLogger initialized, logging to: " << outputFileName << endl;
}

void PacketLogger::handleMessage(cMessage *msg)
{
    if (auto packet = dynamic_cast<Packet*>(msg)) {
        logPacket(packet);
    }
    
    // Forward packet
    send(msg, "out");
}

void PacketLogger::logPacket(Packet *packet)
{
    double timestamp = simTime().dbl();
    std::string srcIp = "unknown";
    std::string dstIp = "unknown";
    int srcPort = 0;
    int dstPort = 0;
    std::string protocol = "unknown";
    int packetSize = packet->getByteLength();
    std::string mqttType = "none";
    
    // Extract IP header
    auto ipv4Header = packet->peekAtFront<Ipv4Header>();
    if (ipv4Header) {
        srcIp = ipv4Header->getSrcAddress().str();
        dstIp = ipv4Header->getDestAddress().str();
        protocol = std::to_string(ipv4Header->getProtocolId());
        
        // Check for TCP
        if (ipv4Header->getProtocolId() == IP_PROT_TCP) {
            auto tcpHeader = packet->peekDataAt<inet::tcp::TcpHeader>(ipv4Header->getChunkLength());
            if (tcpHeader) {
                srcPort = tcpHeader->getSrcPort();
                dstPort = tcpHeader->getDestPort();
                protocol = "TCP";
                
                // Check if it's MQTT (port 1883)
                if (srcPort == 1883 || dstPort == 1883) {
                    mqttType = getMqttMessageType(packet);
                }
            }
        }
        // Check for UDP
        else if (ipv4Header->getProtocolId() == IP_PROT_UDP) {
            auto udpHeader = packet->peekDataAt<UdpHeader>(ipv4Header->getChunkLength());
            if (udpHeader) {
                srcPort = udpHeader->getSrcPort();
                dstPort = udpHeader->getDestPort();
                protocol = "UDP";
            }
        }
    }
    
    // Write to CSV
    logFile << timestamp << ","
            << srcIp << ","
            << dstIp << ","
            << srcPort << ","
            << dstPort << ","
            << protocol << ","
            << packetSize << ","
            << mqttType << "\n";
    
    // Flush periodically
    static int logCount = 0;
    if (++logCount % 100 == 0) {
        logFile.flush();
    }
}

std::string PacketLogger::getMqttMessageType(Packet *packet)
{
    // Try to extract MQTT message type from packet payload
    // This is simplified - in reality you'd parse the MQTT protocol properly
    
    try {
        auto data = packet->peekData();
        if (data) {
            // Check packet name for MQTT message type
            std::string name = packet->getName();
            if (name.find("CONNECT") != std::string::npos) return "CONNECT";
            if (name.find("CONNACK") != std::string::npos) return "CONNACK";
            if (name.find("PUBLISH") != std::string::npos) return "PUBLISH";
            if (name.find("PUBACK") != std::string::npos) return "PUBACK";
            if (name.find("PUBREC") != std::string::npos) return "PUBREC";
            if (name.find("PUBREL") != std::string::npos) return "PUBREL";
            if (name.find("PUBCOMP") != std::string::npos) return "PUBCOMP";
            if (name.find("SUBSCRIBE") != std::string::npos) return "SUBSCRIBE";
            if (name.find("SUBACK") != std::string::npos) return "SUBACK";
            if (name.find("PINGREQ") != std::string::npos) return "PINGREQ";
            if (name.find("PINGRESP") != std::string::npos) return "PINGRESP";
            if (name.find("DISCONNECT") != std::string::npos) return "DISCONNECT";
        }
    } catch (...) {
        return "unknown";
    }
    
    return "mqtt_data";
}

void PacketLogger::finish()
{
    if (logFile.is_open()) {
        logFile.flush();
        logFile.close();
    }
    
    EV_INFO << "PacketLogger finished, log saved to: " << outputFileName << endl;
}
