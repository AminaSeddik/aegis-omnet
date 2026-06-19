//
// MQTT Client Header - Enhanced with QoS 1 Support
//

#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include <omnetpp.h>
#include "../common/MqttMessage_m.h"
#include <string>
#include <vector>
#include <map>

using namespace omnetpp;

class MqttClient : public cSimpleModule
{
  private:
    std::string clientId;
    std::string publishTopic;
    std::string publishPayload;
    double publishInterval;
    int publishQos;
    bool publishRetain;
    cMessage *publishTimer;
    bool connected;
    cMessage *pingTimer;          // NEW!
    int keepAliveInterval;        // NEW!
    simtime_t lastPingTime;       // NEW!

    std::vector<std::string> subscribeTopics;
    int nextPacketId;

    std::map<int, MqttPublish*> pendingPublish;   // QoS 1
    std::map<int, MqttPublish*> pendingQoS2;      // NEW! QoS 2

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;

    void sendConnect();
    void sendPublish();
    void sendSubscribe();
    void sendPing();
  public:
    MqttClient();
    virtual ~MqttClient();
};

Define_Module(MqttClient);

#endif
