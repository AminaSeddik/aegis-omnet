//
// AI Integration Module for Medical IoT IDS
//

#include <omnetpp.h>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <cmath>

using namespace omnetpp;

class AIIntegration : public cSimpleModule
{
  private:
    int pkt_count = 0;
    double bytes_total = 0;
    std::vector<double> bytes_list;
    int proto_tcp = 0, proto_udp = 0, proto_icmp = 0, proto_mqtt = 0;
    int mqtt_connect = 0, mqtt_publish = 0, mqtt_subscribe = 0;
    int mqtt_pingreq = 0, mqtt_pingresp = 0;
    
    simtime_t windowStart;
    double windowSize = 1.0;
    std::vector<int> pkt_history;
    std::string apiUrl = "http://localhost:8000/predict";
    std::ofstream logFile;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
    
    void sendToAPI();
    void resetWindow();
    double calculateStd();
};

Define_Module(AIIntegration);

void AIIntegration::initialize()
{
    windowStart = simTime();
    logFile.open("ai_predictions.csv");
    logFile << "time,prediction,confidence,pkt_count,proto_tcp,proto_udp,proto_icmp\n";
    EV << "AI Integration initialized." << endl;
}

void AIIntegration::handleMessage(cMessage *msg)
{
    if (simTime() - windowStart >= windowSize) {
        sendToAPI();
        resetWindow();
    }
    
    pkt_count++;
    
    // Get byte length - try cPacket first
    long bytes = 100;  // default
    if (cPacket *pkt = dynamic_cast<cPacket*>(msg)) {
        bytes = pkt->getByteLength();
    }
    bytes_total += bytes;
    if (bytes_list.size() < 1000) bytes_list.push_back(bytes);
    
    std::string name = msg->getName();
    if (name.find("tcp") != std::string::npos || name.find("TCP") != std::string::npos) {
        proto_tcp++;
    } else if (name.find("udp") != std::string::npos || name.find("UDP") != std::string::npos) {
        proto_udp++;
    } else if (name.find("icmp") != std::string::npos || name.find("ping") != std::string::npos) {
        proto_icmp++;
    } else if (name.find("mqtt") != std::string::npos || name.find("MQTT") != std::string::npos) {
        proto_mqtt++;
        proto_tcp++;
        if (name.find("CONNECT") != std::string::npos) mqtt_connect++;
        else if (name.find("PUBLISH") != std::string::npos) mqtt_publish++;
        else if (name.find("SUBSCRIBE") != std::string::npos) mqtt_subscribe++;
        else if (name.find("PINGREQ") != std::string::npos) mqtt_pingreq++;
        else if (name.find("PINGRESP") != std::string::npos) mqtt_pingresp++;
    }
    
    delete msg;
}

void AIIntegration::sendToAPI()
{
    if (pkt_count == 0) return;
    
    double bytes_mean = bytes_total / pkt_count;
    double bytes_std = calculateStd();
    double total = pkt_count > 0 ? pkt_count : 1;
    
    pkt_history.push_back(pkt_count);
    if (pkt_history.size() > 10) pkt_history.erase(pkt_history.begin());
    
    double rate_5s_mean = 0, rate_10s_mean = 0;
    int n5 = std::min((int)pkt_history.size(), 5);
    for (int i = 0; i < n5; i++) rate_5s_mean += pkt_history[pkt_history.size()-1-i];
    rate_5s_mean /= n5;
    for (size_t i = 0; i < pkt_history.size(); i++) rate_10s_mean += pkt_history[i];
    rate_10s_mean /= pkt_history.size();
    
    std::stringstream json;
    json << "{";
    json << "\"pkt_count\":" << pkt_count << ",";
    json << "\"bytes_mean\":" << bytes_mean << ",";
    json << "\"bytes_std\":" << bytes_std << ",";
    json << "\"entropy\":3.0,";
    json << "\"unique_modules\":85,";
    json << "\"proto_tcp\":" << proto_tcp << ",";
    json << "\"proto_udp\":" << proto_udp << ",";
    json << "\"proto_icmp\":" << proto_icmp << ",";
    json << "\"proto_mqtt\":" << proto_mqtt << ",";
    json << "\"tcp_ratio\":" << proto_tcp/total << ",";
    json << "\"udp_ratio\":" << proto_udp/total << ",";
    json << "\"icmp_ratio\":" << proto_icmp/total << ",";
    json << "\"mqtt_ratio\":" << proto_mqtt/total << ",";
    json << "\"mqtt_connect\":" << mqtt_connect << ",";
    json << "\"mqtt_connack\":" << mqtt_connect << ",";
    json << "\"mqtt_publish\":" << mqtt_publish << ",";
    json << "\"mqtt_puback\":" << mqtt_publish << ",";
    json << "\"mqtt_pubrec\":0,\"mqtt_pubrel\":0,\"mqtt_pubcomp\":0,";
    json << "\"mqtt_subscribe\":" << mqtt_subscribe << ",";
    json << "\"mqtt_suback\":" << mqtt_subscribe << ",";
    json << "\"mqtt_unsubscribe\":0,\"mqtt_unsuback\":0,";
    json << "\"mqtt_pingreq\":" << mqtt_pingreq << ",";
    json << "\"mqtt_pingresp\":" << mqtt_pingresp << ",";
    json << "\"mqtt_disconnect\":0,";
    json << "\"pkt_rate_5s_mean\":" << rate_5s_mean << ",";
    json << "\"pkt_rate_5s_std\":0,";
    json << "\"pkt_rate_10s_mean\":" << rate_10s_mean << ",";
    json << "\"pkt_rate_10s_std\":0";
    json << "}";
    
    std::string cmd = "curl -s -X POST " + apiUrl + " -H 'Content-Type: application/json' -d '" + json.str() + "' 2>/dev/null";
    
    FILE* pipe = popen(cmd.c_str(), "r");
    if (pipe) {
        char buffer[256];
        std::string result;
        while (fgets(buffer, sizeof(buffer), pipe)) result += buffer;
        pclose(pipe);
        
        EV << "t=" << simTime() << " AI: " << result << endl;
        logFile << simTime() << "," << result << "," << pkt_count << "," << proto_tcp << "," << proto_udp << "," << proto_icmp << "\n";
        logFile.flush();
    }
}

void AIIntegration::resetWindow()
{
    windowStart = simTime();
    pkt_count = 0;
    bytes_total = 0;
    bytes_list.clear();
    proto_tcp = proto_udp = proto_icmp = proto_mqtt = 0;
    mqtt_connect = mqtt_publish = mqtt_subscribe = 0;
    mqtt_pingreq = mqtt_pingresp = 0;
}

double AIIntegration::calculateStd()
{
    if (bytes_list.size() < 2) return 0;
    double mean = bytes_total / bytes_list.size();
    double sum = 0;
    for (double b : bytes_list) sum += (b - mean) * (b - mean);
    return sqrt(sum / bytes_list.size());
}

void AIIntegration::finish()
{
    logFile.close();
}
