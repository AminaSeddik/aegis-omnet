//
// INET-Compatible MQTT Broker Application - FIXED
//
#ifndef MQTT_BROKER_APP_H
#define MQTT_BROKER_APP_H

#include <omnetpp.h>
#include "inet/applications/base/ApplicationBase.h"
#include "inet/transportlayer/contract/tcp/TcpSocket.h"
#include "../common/MqttMessage_m.h"
#include <map>
#include <set>
#include <string>

using namespace omnetpp;
using namespace inet;

class MqttBrokerApp : public ApplicationBase, public TcpSocket::ICallback
{
  private:
    int serverPort;
    TcpSocket serverSocket;
    std::map<int, TcpSocket*> clientSockets;

    // MQTT Broker State
    std::map<std::string, int> clients; // clientId -> socketId
    std::map<std::string, std::set<std::string>> subscriptions; // topic -> set of clientIds

    // Statistics
    simsignal_t packetSentSignal;
    simsignal_t packetReceivedSignal;
    simsignal_t numClientsSignal;

  protected:
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessageWhenUp(cMessage *msg) override;
    virtual void finish() override;

    // Lifecycle
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;

    // TcpSocket::ICallback methods
    virtual void socketDataArrived(TcpSocket *socket, Packet *packet, bool urgent) override;
    virtual void socketAvailable(TcpSocket *socket, TcpAvailableInfo *availableInfo) override;
    virtual void socketEstablished(TcpSocket *socket) override;
    virtual void socketPeerClosed(TcpSocket *socket) override;
    virtual void socketClosed(TcpSocket *socket) override;
    virtual void socketFailure(TcpSocket *socket, int code) override;
    virtual void socketStatusArrived(TcpSocket *socket, TcpStatusInfo *status) override {}
    virtual void socketDeleted(TcpSocket *socket) override {}

  public:
    virtual ~MqttBrokerApp();
};

#endif
