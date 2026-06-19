// =============================================================================
// NetworkStatsCollector v7.0 - WITH MQTT MESSAGE TYPE DETECTION
// =============================================================================

#include <omnetpp.h>
#include <fstream>
#include <sstream>
#include <map>
#include <set>
#include <cmath>
#include <algorithm>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "inet/common/packet/Packet.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#include "inet/transportlayer/tcp_common/TcpHeader_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"

using namespace omnetpp;
using namespace inet;

class NetworkStatsCollector : public cSimpleModule, public cListener
{
  protected:
    std::string serverAddress;
    int serverPort;
    double collectionInterval;
    cMessage *collectTimer;
    std::set<std::pair<cComponent*, simsignal_t>> subscribed;

    std::ofstream debugFile;
    bool debugEnabled = true;
    int debugPacketCount = 0;

    // Basic stats
    int pkt_count = 0;
    long total_bytes = 0;
    std::vector<int> packetSizes;
    std::set<std::string> uniqueModules;

    // Protocol counts
    int proto_tcp = 0;
    int proto_udp = 0;
    int proto_icmp = 0;
    int proto_mqtt = 0;
    int proto_arp = 0;
    int proto_other = 0;

    // TCP flags
    int tcp_syn = 0, tcp_ack = 0, tcp_rst = 0, tcp_fin = 0;

    // MQTT Message Types - NOW PROPERLY DETECTED!
    int mqtt_connect = 0;
    int mqtt_connack = 0;
    int mqtt_publish = 0;
    int mqtt_puback = 0;
    int mqtt_pubrec = 0;
    int mqtt_pubrel = 0;
    int mqtt_pubcomp = 0;
    int mqtt_subscribe = 0;
    int mqtt_suback = 0;
    int mqtt_unsubscribe = 0;
    int mqtt_unsuback = 0;
    int mqtt_pingreq = 0;
    int mqtt_pingresp = 0;
    int mqtt_disconnect = 0;

    // Flow tracking
    std::set<int> uniqueDstPorts;
    std::set<int> uniqueSrcPorts;
    std::set<std::string> uniqueSrcIPs;
    std::set<std::string> uniqueDstIPs;
    long bytes_outbound = 0;
    long bytes_inbound = 0;

    std::string internalNetworkPrefix = "10.";

    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
    virtual void receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details) override;

    void resetCounters();
    void collectAndSendStatistics();
    void sendToAI(const std::string& jsonData);
    void safeSubscribe(cComponent *component, simsignal_t signal);
    void subscribeRecursively(cModule *module);
    void inspectPacket(cObject *obj, cComponent *source);
    void detectMqttMessageType(const std::string& pktName);
};

Define_Module(NetworkStatsCollector);

void NetworkStatsCollector::safeSubscribe(cComponent *component, simsignal_t signal)
{
    auto key = std::make_pair(component, signal);
    if (subscribed.find(key) == subscribed.end()) {
        try {
            component->subscribe(signal, this);
            subscribed.insert(key);
        } catch (...) {}
    }
}

void NetworkStatsCollector::subscribeRecursively(cModule *module)
{
    const char* signals[] = {
        "packetSent", "packetReceived",
        "packetSentToUpper", "packetReceivedFromUpper",
        "packetSentToLower", "packetReceivedFromLower",
        "packetDropped"
    };

    for (const char* sigName : signals) {
        try {
            simsignal_t sig = registerSignal(sigName);
            safeSubscribe(module, sig);
        } catch (...) {}
    }

    for (cModule::SubmoduleIterator it(module); !it.end(); ++it) {
        subscribeRecursively(*it);
    }
}

void NetworkStatsCollector::initialize()
{
    serverAddress = par("serverAddress").stringValue();
    serverPort = par("serverPort").intValue();
    collectionInterval = par("collectionInterval").doubleValue();

    if (debugEnabled) {
        debugFile.open("/tmp/packet_debug_v7.txt", std::ios::out);
        debugFile << "=== NetworkStatsCollector v7.0 - MQTT Detection ===" << std::endl;
    }

    cModule *network = getSimulation()->getSystemModule();
    subscribeRecursively(network);

    if (debugEnabled) {
        debugFile << "Subscribed to " << subscribed.size() << " signals" << std::endl;
        debugFile.flush();
    }

    collectTimer = new cMessage("collectTimer");
    scheduleAt(simTime() + collectionInterval, collectTimer);
}

void NetworkStatsCollector::handleMessage(cMessage *msg)
{
    if (msg == collectTimer) {
        collectAndSendStatistics();
        resetCounters();
        scheduleAt(simTime() + collectionInterval, collectTimer);
    }
}

void NetworkStatsCollector::receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details)
{
    inspectPacket(obj, source);
}

void NetworkStatsCollector::detectMqttMessageType(const std::string& pktName)
{
    // Detect MQTT message types from packet name
    if (pktName.find("MQTT_CONNECT") != std::string::npos || pktName.find("MqttConnect") != std::string::npos) {
        mqtt_connect++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_CONNACK") != std::string::npos || pktName.find("MqttConnack") != std::string::npos) {
        mqtt_connack++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_PUBLISH") != std::string::npos || pktName.find("MqttPublish") != std::string::npos) {
        mqtt_publish++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_PUBACK") != std::string::npos || pktName.find("MqttPuback") != std::string::npos) {
        mqtt_puback++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_PUBREC") != std::string::npos || pktName.find("MqttPubrec") != std::string::npos) {
        mqtt_pubrec++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_PUBREL") != std::string::npos || pktName.find("MqttPubrel") != std::string::npos) {
        mqtt_pubrel++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_PUBCOMP") != std::string::npos || pktName.find("MqttPubcomp") != std::string::npos) {
        mqtt_pubcomp++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_SUBSCRIBE") != std::string::npos || pktName.find("MqttSubscribe") != std::string::npos) {
        mqtt_subscribe++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_SUBACK") != std::string::npos || pktName.find("MqttSuback") != std::string::npos) {
        mqtt_suback++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_UNSUBSCRIBE") != std::string::npos || pktName.find("MqttUnsubscribe") != std::string::npos) {
        mqtt_unsubscribe++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_UNSUBACK") != std::string::npos || pktName.find("MqttUnsuback") != std::string::npos) {
        mqtt_unsuback++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_PINGREQ") != std::string::npos || pktName.find("MqttPingreq") != std::string::npos) {
        mqtt_pingreq++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_PINGRESP") != std::string::npos || pktName.find("MqttPingresp") != std::string::npos) {
        mqtt_pingresp++;
        proto_mqtt++;
    }
    else if (pktName.find("MQTT_DISCONNECT") != std::string::npos || pktName.find("MqttDisconnect") != std::string::npos) {
        mqtt_disconnect++;
        proto_mqtt++;
    }
}

void NetworkStatsCollector::inspectPacket(cObject *obj, cComponent *source)
{
    if (!obj) return;

    pkt_count++;
    std::string sourcePath = source->getFullPath();
    std::string sourcePathLower = sourcePath;
    std::transform(sourcePathLower.begin(), sourcePathLower.end(), sourcePathLower.begin(), ::tolower);

    std::string pktName = "";
    std::string pktClassName = obj->getClassName();
    int size = 0;

    inet::Packet *inetPacket = dynamic_cast<inet::Packet*>(obj);
    cPacket *cpacket = dynamic_cast<cPacket*>(obj);

    if (inetPacket) {
        pktName = inetPacket->getName();
        size = inetPacket->getByteLength();
    } else if (cpacket) {
        pktName = cpacket->getName();
        size = cpacket->getByteLength();
    }

    total_bytes += size;
    packetSizes.push_back(size);
    uniqueModules.insert(sourcePath);

    std::string pktNameLower = pktName;
    std::transform(pktNameLower.begin(), pktNameLower.end(), pktNameLower.begin(), ::tolower);

    // Debug first 200 packets
    if (debugEnabled && debugPacketCount < 200) {
        debugFile << "PKT[" << debugPacketCount << "] name=" << pktName 
                  << " class=" << pktClassName 
                  << " size=" << size 
                  << " src=" << sourcePath << std::endl;
        debugPacketCount++;
        debugFile.flush();
    }

    bool detected = false;

    // === MQTT DETECTION FIRST (by packet name) ===
    if (pktName.find("MQTT") != std::string::npos || pktName.find("Mqtt") != std::string::npos) {
        detectMqttMessageType(pktName);
        detected = true;
    }

    // === Protocol Tag Detection ===
    if (inetPacket && !detected) {
        try {
            auto protocolTag = inetPacket->findTag<PacketProtocolTag>();
            if (protocolTag) {
                const Protocol *protocol = protocolTag->getProtocol();
                if (protocol) {
                    std::string protoName = protocol->getName();
                    std::string protoNameLower = protoName;
                    std::transform(protoNameLower.begin(), protoNameLower.end(), protoNameLower.begin(), ::tolower);

                    if (protoNameLower.find("tcp") != std::string::npos) {
                        proto_tcp++; detected = true;
                    } else if (protoNameLower.find("udp") != std::string::npos) {
                        proto_udp++; detected = true;
                    } else if (protoNameLower.find("icmp") != std::string::npos) {
                        proto_icmp++; detected = true;
                    } else if (protoNameLower.find("arp") != std::string::npos) {
                        proto_arp++; detected = true;
                    }
                }
            }
        } catch (...) {}
    }

    // === Packet Name Detection ===
    if (!detected) {
        if (pktNameLower.find("arp") != std::string::npos) {
            proto_arp++; detected = true;
        } else if (pktNameLower.find("icmp") != std::string::npos || pktNameLower.find("ping") != std::string::npos) {
            proto_icmp++; detected = true;
        } else if (pktNameLower.find("tcpseg") != std::string::npos || pktNameLower.find("tcp") != std::string::npos) {
            proto_tcp++; detected = true;
        } else if (pktNameLower.find("udppacket") != std::string::npos || pktNameLower.find("udpbasic") != std::string::npos || pktNameLower.find("udp") != std::string::npos) {
            proto_udp++; detected = true;
        }
    }

    // === Source Module Path Detection ===
    if (!detected) {
        if (sourcePathLower.find(".tcp.") != std::string::npos || sourcePathLower.find(".tcp") != std::string::npos) {
            proto_tcp++; detected = true;
        } else if (sourcePathLower.find(".udp.") != std::string::npos || sourcePathLower.find(".udp") != std::string::npos ||
                   sourcePathLower.find("udpapp") != std::string::npos || sourcePathLower.find("udpbasicapp") != std::string::npos) {
            proto_udp++; detected = true;
        } else if (sourcePathLower.find(".icmp") != std::string::npos || sourcePathLower.find("pingapp") != std::string::npos) {
            proto_icmp++; detected = true;
        } else if (sourcePathLower.find(".arp") != std::string::npos) {
            proto_arp++; detected = true;
        } else if (sourcePathLower.find("mqtt") != std::string::npos) {
            proto_mqtt++; detected = true;
        }
    }

    // === Class Name Detection ===
    if (!detected) {
        std::string classNameLower = pktClassName;
        std::transform(classNameLower.begin(), classNameLower.end(), classNameLower.begin(), ::tolower);

        if (classNameLower.find("tcp") != std::string::npos) {
            proto_tcp++; detected = true;
        } else if (classNameLower.find("udp") != std::string::npos) {
            proto_udp++; detected = true;
        } else if (classNameLower.find("icmp") != std::string::npos) {
            proto_icmp++; detected = true;
        } else if (classNameLower.find("arp") != std::string::npos) {
            proto_arp++; detected = true;
        } else if (classNameLower.find("mqtt") != std::string::npos) {
            proto_mqtt++; detected = true;
        }
    }

    if (!detected) {
        proto_other++;
    }
}

void NetworkStatsCollector::collectAndSendStatistics()
{
    if (debugEnabled) {
        debugFile << "t=" << simTime()
                  << " pkt=" << pkt_count
                  << " tcp=" << proto_tcp
                  << " udp=" << proto_udp
                  << " icmp=" << proto_icmp
                  << " arp=" << proto_arp
                  << " mqtt=" << proto_mqtt
                  << " mqtt_pub=" << mqtt_publish
                  << " mqtt_con=" << mqtt_connect
                  << " other=" << proto_other
                  << std::endl;
        debugFile.flush();
    }

    double bytes_mean = (pkt_count > 0) ? (double)total_bytes / pkt_count : 0;
    double bytes_std = 0;
    if (pkt_count > 1) {
        double sum_sq = 0;
        for (int s : packetSizes) {
            sum_sq += (s - bytes_mean) * (s - bytes_mean);
        }
        bytes_std = std::sqrt(sum_sq / pkt_count);
    }

    double entropy = 0;
    if (!packetSizes.empty()) {
        std::map<int, int> sizeCounts;
        for (int s : packetSizes) sizeCounts[s]++;
        for (const auto& p : sizeCounts) {
            double pr = (double)p.second / packetSizes.size();
            if (pr > 0) entropy -= pr * std::log2(pr);
        }
    }

    int total_proto = proto_tcp + proto_udp + proto_icmp + proto_arp + proto_mqtt + proto_other;
    if (total_proto == 0) total_proto = 1;

    double tcp_ratio = (double)proto_tcp / total_proto;
    double udp_ratio = (double)proto_udp / total_proto;
    double icmp_ratio = (double)proto_icmp / total_proto;
    double mqtt_ratio = (double)proto_mqtt / total_proto;
    double arp_ratio = (double)proto_arp / total_proto;

    std::ostringstream json;
    json << "{";
    json << "\"pkt_count\":" << pkt_count << ",";
    json << "\"bytes_mean\":" << bytes_mean << ",";
    json << "\"bytes_std\":" << bytes_std << ",";
    json << "\"entropy\":" << entropy << ",";
    json << "\"unique_modules\":" << uniqueModules.size() << ",";
    json << "\"proto_tcp\":" << proto_tcp << ",";
    json << "\"proto_udp\":" << proto_udp << ",";
    json << "\"proto_icmp\":" << proto_icmp << ",";
    json << "\"proto_mqtt\":" << proto_mqtt << ",";
    json << "\"proto_arp\":" << proto_arp << ",";
    json << "\"tcp_ratio\":" << tcp_ratio << ",";
    json << "\"udp_ratio\":" << udp_ratio << ",";
    json << "\"icmp_ratio\":" << icmp_ratio << ",";
    json << "\"mqtt_ratio\":" << mqtt_ratio << ",";
    json << "\"arp_ratio\":" << arp_ratio << ",";
    json << "\"mqtt_connect\":" << mqtt_connect << ",";
    json << "\"mqtt_connack\":" << mqtt_connack << ",";
    json << "\"mqtt_publish\":" << mqtt_publish << ",";
    json << "\"mqtt_puback\":" << mqtt_puback << ",";
    json << "\"mqtt_pubrec\":" << mqtt_pubrec << ",";
    json << "\"mqtt_pubrel\":" << mqtt_pubrel << ",";
    json << "\"mqtt_pubcomp\":" << mqtt_pubcomp << ",";
    json << "\"mqtt_subscribe\":" << mqtt_subscribe << ",";
    json << "\"mqtt_suback\":" << mqtt_suback << ",";
    json << "\"mqtt_unsubscribe\":" << mqtt_unsubscribe << ",";
    json << "\"mqtt_unsuback\":" << mqtt_unsuback << ",";
    json << "\"mqtt_pingreq\":" << mqtt_pingreq << ",";
    json << "\"mqtt_pingresp\":" << mqtt_pingresp << ",";
    json << "\"mqtt_disconnect\":" << mqtt_disconnect << ",";
    json << "\"unique_dst_ports\":" << uniqueDstPorts.size() << ",";
    json << "\"unique_src_ips\":" << uniqueSrcIPs.size() << ",";
    json << "\"tcp_syn\":" << tcp_syn << ",";
    json << "\"tcp_ack\":" << tcp_ack << ",";
    json << "\"tcp_rst\":" << tcp_rst << ",";
    json << "\"tcp_fin\":" << tcp_fin << ",";
    json << "\"bytes_outbound\":" << bytes_outbound << ",";
    json << "\"bytes_inbound\":" << bytes_inbound << ",";
    json << "\"pkt_rate\":" << (double)pkt_count / collectionInterval;
    json << "}";

    sendToAI(json.str());
}

void NetworkStatsCollector::sendToAI(const std::string& jsonData)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return;

    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(serverPort);
    inet_pton(AF_INET, serverAddress.c_str(), &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        close(sock);
        return;
    }

    std::ostringstream request;
    request << "POST /predict HTTP/1.1\r\n";
    request << "Host: " << serverAddress << ":" << serverPort << "\r\n";
    request << "Content-Type: application/json\r\n";
    request << "Content-Length: " << jsonData.length() << "\r\n";
    request << "Connection: close\r\n\r\n";
    request << jsonData;

    ::send(sock, request.str().c_str(), request.str().length(), 0);

    char buffer[4096] = {0};
    read(sock, buffer, 4096);
    close(sock);
}

void NetworkStatsCollector::resetCounters()
{
    pkt_count = 0;
    total_bytes = 0;
    packetSizes.clear();
    uniqueModules.clear();
    proto_tcp = proto_udp = proto_icmp = proto_mqtt = proto_arp = proto_other = 0;
    mqtt_connect = mqtt_connack = mqtt_publish = mqtt_puback = 0;
    mqtt_pubrec = mqtt_pubrel = mqtt_pubcomp = mqtt_subscribe = 0;
    mqtt_suback = mqtt_unsubscribe = mqtt_unsuback = 0;
    mqtt_pingreq = mqtt_pingresp = mqtt_disconnect = 0;
    uniqueDstPorts.clear();
    uniqueSrcPorts.clear();
    uniqueSrcIPs.clear();
    uniqueDstIPs.clear();
    tcp_syn = tcp_ack = tcp_rst = tcp_fin = 0;
    bytes_outbound = bytes_inbound = 0;
}

void NetworkStatsCollector::finish()
{
    cancelAndDelete(collectTimer);
    if (debugEnabled) {
        debugFile << "\n=== FINAL SUMMARY ===" << std::endl;
        debugFile << "Total packets debugged: " << debugPacketCount << std::endl;
        debugFile.close();
    }
}
