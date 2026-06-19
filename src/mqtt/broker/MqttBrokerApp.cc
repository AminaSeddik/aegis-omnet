//
// INET-Compatible MQTT Broker Application - FIXED
//
#include "MqttBrokerApp.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/ByteCountChunk.h"

Define_Module(MqttBrokerApp);

MqttBrokerApp::~MqttBrokerApp()
{
    for (auto& pair : clientSockets) {
        delete pair.second;
    }
}

void MqttBrokerApp::initialize(int stage)
{
    ApplicationBase::initialize(stage);

    if (stage == INITSTAGE_LOCAL) {
        serverPort = par("port");

        packetSentSignal = registerSignal("packetSent");
        packetReceivedSignal = registerSignal("packetReceived");
        numClientsSignal = registerSignal("numClients");

        serverSocket.setOutputGate(gate("socketOut"));
        serverSocket.setCallback(this);
    }
}

void MqttBrokerApp::handleStartOperation(LifecycleOperation *operation)
{
    serverSocket.bind(serverPort);
    serverSocket.listen();

    EV_INFO << "MQTT Broker listening on port " << serverPort << endl;
}

void MqttBrokerApp::handleStopOperation(LifecycleOperation *operation)
{
    serverSocket.close();
    for (auto& pair : clientSockets) {
        pair.second->close();
    }
}

void MqttBrokerApp::handleCrashOperation(LifecycleOperation *operation)
{
    serverSocket.destroy();
    for (auto& pair : clientSockets) {
        pair.second->destroy();
    }
}

void MqttBrokerApp::handleMessageWhenUp(cMessage *msg)
{
    if (serverSocket.belongsToSocket(msg)) {
        serverSocket.processMessage(msg);
        return;
    }

    TcpSocket *socket = nullptr;
    for (auto& pair : clientSockets) {
        if (pair.second->belongsToSocket(msg)) {
            socket = pair.second;
            break;
        }
    }

    if (socket) {
        socket->processMessage(msg);
    } else {
        delete msg;
    }
}

void MqttBrokerApp::socketAvailable(TcpSocket *socket, TcpAvailableInfo *availableInfo)
{
    TcpSocket *newSocket = new TcpSocket(availableInfo);
    newSocket->setOutputGate(gate("socketOut"));
    newSocket->setCallback(this);

    int newSocketId = newSocket->getSocketId();
    clientSockets[newSocketId] = newSocket;

    serverSocket.accept(availableInfo->getNewSocketId());

    EV_INFO << "New client connection, socketId=" << newSocketId << endl;
    emit(numClientsSignal, (long)clientSockets.size());
}

void MqttBrokerApp::socketEstablished(TcpSocket *socket)
{
    EV_INFO << "Client socket established" << endl;
}

void MqttBrokerApp::socketDataArrived(TcpSocket *socket, Packet *packet, bool urgent)
{
    emit(packetReceivedSignal, packet);
    
    // Send CONNACK response using proper packet creation
    auto responsePacket = new Packet("MQTT_CONNACK");
    auto chunk = makeShared<ByteCountChunk>(B(4));
    responsePacket->insertAtBack(chunk);
    
    socket->send(responsePacket);
    emit(packetSentSignal, responsePacket);

    EV_INFO << "Received MQTT message, sent CONNACK" << endl;
    delete packet;
}

void MqttBrokerApp::socketPeerClosed(TcpSocket *socket)
{
    EV_INFO << "Client disconnected" << endl;
    socket->close();
}

void MqttBrokerApp::socketClosed(TcpSocket *socket)
{
    int socketId = socket->getSocketId();

    // Remove from clients map
    for (auto it = clients.begin(); it != clients.end(); ) {
        if (it->second == socketId) {
            it = clients.erase(it);
        } else {
            ++it;
        }
    }

    // Clean up socket
    auto it = clientSockets.find(socketId);
    if (it != clientSockets.end()) {
        delete it->second;
        clientSockets.erase(it);
    }

    emit(numClientsSignal, (long)clientSockets.size());
}

void MqttBrokerApp::socketFailure(TcpSocket *socket, int code)
{
    EV_WARN << "Socket failure, code: " << code << endl;
}

void MqttBrokerApp::finish()
{
    EV_INFO << "MQTT Broker finished. Total clients: " << clients.size() << endl;
    ApplicationBase::finish();
}
