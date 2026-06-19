//
// INET-Compatible MQTT Client Application Header - FIXED
//
#ifndef MQTT_CLIENT_APP_H
#define MQTT_CLIENT_APP_H

#include <omnetpp.h>
#include "inet/applications/base/ApplicationBase.h"
#include "inet/transportlayer/contract/tcp/TcpSocket.h"
#include "../common/MqttMessage_m.h"
#include <map>
#include <vector>
#include <string>

using namespace omnetpp;
using namespace inet;

class MqttClientApp : public ApplicationBase, public TcpSocket::ICallback
{
  private:
    // Parameters
    std::string clientId;
    std::string brokerAddress;
    int brokerPort;
    std::string publishTopic;
    std::string publishPayload;
    simtime_t publishInterval;
    int publishQos;
    bool publishRetain;
    std::vector<std::string> subscribeTopics;
    int keepAliveInterval;

    // State
    TcpSocket socket;
    bool connected = false;
    int nextPacketId = 1;
    std::map<int, MqttPublish*> pendingPublishQoS1;
    std::map<int, MqttPublish*> pendingPublishQoS2;

    // Timers
    cMessage *connectTimer = nullptr;
    cMessage *publishTimer = nullptr;
    cMessage *pingTimer = nullptr;

    // Statistics signals
    simsignal_t packetSentSignal;
    simsignal_t packetReceivedSignal;
    
    // MQTT message type signals (14 types)
    simsignal_t mqttConnectSignal;
    simsignal_t mqttConnackSignal;
    simsignal_t mqttPublishSignal;
    simsignal_t mqttPubackSignal;
    simsignal_t mqttPubrecSignal;
    simsignal_t mqttPubrelSignal;
    simsignal_t mqttPubcompSignal;
    simsignal_t mqttSubscribeSignal;
    simsignal_t mqttSubackSignal;
    simsignal_t mqttUnsubscribeSignal;
    simsignal_t mqttUnsubackSignal;
    simsignal_t mqttPingreqSignal;
    simsignal_t mqttPingrespSignal;
    simsignal_t mqttDisconnectSignal;

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessageWhenUp(cMessage *msg) override;
    virtual void finish() override;

    // Lifecycle
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;

    // TcpSocket::ICallback
    virtual void socketDataArrived(TcpSocket *socket, Packet *packet, bool urgent) override;
    virtual void socketAvailable(TcpSocket *socket, TcpAvailableInfo *availableInfo) override {}
    virtual void socketEstablished(TcpSocket *socket) override;
    virtual void socketPeerClosed(TcpSocket *socket) override;
    virtual void socketClosed(TcpSocket *socket) override;
    virtual void socketFailure(TcpSocket *socket, int code) override;
    virtual void socketStatusArrived(TcpSocket *socket, TcpStatusInfo *status) override {}
    virtual void socketDeleted(TcpSocket *socket) override {}

    // MQTT operations
    Packet* createMqttPacket(const char* name, int msgType, int size);
    void sendConnect();
    void sendPublish();
    void sendSubscribe();
    void sendPing();
    void sendPuback(int packetId);
    void sendPubrec(int packetId);
    void sendPubrel(int packetId);
    void sendPubcomp(int packetId);
    void sendDisconnect();
    void handleMqttMessage(Packet *packet);

  public:
    virtual ~MqttClientApp();
};

#endif
