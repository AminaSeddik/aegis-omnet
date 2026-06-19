#ifndef __MEDICALIOTNETWORK_NETWORKSTATSCOLLECTOR_H
#define __MEDICALIOTNETWORK_NETWORKSTATSCOLLECTOR_H

#include <omnetpp.h>
#include <vector>
#include <set>
#include <deque>
#include <map>

using namespace omnetpp;

// =============================================================================
// NetworkStatsCollector v3.0 Header
// Collects ALL 31 features required by AI-13-1(edit) trained model
// =============================================================================

class NetworkStatsCollector : public cSimpleModule, public cListener
{
  protected:
    // Configuration
    std::string serverAddress;
    int serverPort;
    double collectionInterval;
    simtime_t lastCollectionTime;
    simtime_t windowStart;

    // =========================================================================
    // FEATURE 1-5: Basic Traffic Statistics
    // =========================================================================
    int pkt_count;
    long total_bytes;
    std::vector<int> packetSizes;
    std::set<std::string> uniqueModules;  // unique_modules

    // =========================================================================
    // FEATURE 6-9: Protocol Counts
    // =========================================================================
    int proto_tcp;
    int proto_udp;
    int proto_icmp;
    int proto_mqtt;
    int proto_arp;    // Extra: for ARP detection
    int proto_other;

    // TCP Flags (for reconnaissance detection)
    int tcp_syn;
    int tcp_ack;
    int tcp_rst;
    int tcp_fin;

    // =========================================================================
    // FEATURE 14-27: MQTT Message Types (ALL 14 types)
    // =========================================================================
    int mqtt_connect;
    int mqtt_connack;
    int mqtt_publish;
    int mqtt_puback;
    int mqtt_pubrec;
    int mqtt_pubrel;
    int mqtt_pubcomp;
    int mqtt_subscribe;
    int mqtt_suback;
    int mqtt_unsubscribe;
    int mqtt_unsuback;
    int mqtt_pingreq;
    int mqtt_pingresp;
    int mqtt_disconnect;

    // =========================================================================
    // Flow Tracking (for various attack detection)
    // =========================================================================
    std::set<int> uniqueDstPorts;
    std::set<std::string> uniqueSrcIPs;
    std::set<std::string> uniqueDstIPs;
    long bytes_outbound;
    long bytes_inbound;

    // =========================================================================
    // FEATURE 28-31: Temporal/Rate Statistics
    // =========================================================================
    std::deque<double> packetTimestamps;  // For rate calculations

    // =========================================================================
    // Helper Functions
    // =========================================================================
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
    virtual void receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details) override;

    void resetCounters();
    void detectProtocol(const std::string& packetName, int packetSize);
    void extractFlowInfo(const std::string& packetName, cComponent* source);
    void collectAndSendStatistics();
    void sendToAI(const std::string& jsonData);

  public:
    virtual ~NetworkStatsCollector();
};

Define_Module(NetworkStatsCollector);

#endif
