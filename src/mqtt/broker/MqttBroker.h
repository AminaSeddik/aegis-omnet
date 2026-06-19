//
// MQTT Broker Header - Enhanced with QoS 1 and Keep-Alive Support
//

#ifndef MQTT_BROKER_H
#define MQTT_BROKER_H

#include <omnetpp.h>
#include "../common/MqttMessage_m.h"
#include <map>
#include <set>
#include <string>

using namespace omnetpp;

class MqttBroker : public cSimpleModule
{
  private:
    int port;
    std::map<std::string, int> clients;
    std::map<std::string, std::set<std::string>> subscriptions;
    std::map<std::string, MqttPublish*> retainedMessages;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;

    void handleConnect(MqttConnect *msg, int gateIndex);
    void handlePublish(MqttPublish *msg, int senderGate);
    void handleSubscribe(MqttSubscribe *msg, int gateIndex);
    void handlePuback(MqttPuback *msg, int gateIndex);
    void handlePingreq(MqttPingreq *msg, int gateIndex);
    void handlePubrel(MqttPubrel *msg, int gateIndex);
    void handlePubrec(MqttPubrec *msg, int gateIndex);
    void handleUnsubscribe(MqttUnsubscribe *msg, int gateIndex);  // NEW!
    void handleDisconnect(MqttDisconnect *msg, int gateIndex);
    bool topicMatches(const std::string& filter, const std::string& topic);  // NEW!
  public:
    MqttBroker();
    virtual ~MqttBroker();
};

Define_Module(MqttBroker);

#endif
