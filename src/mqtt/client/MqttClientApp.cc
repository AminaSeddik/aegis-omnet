//
// INET-Compatible MQTT Client Application - FIXED VERSION
//
#include "MqttClientApp.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/common/packet/Packet.h"
#include "inet/common/packet/chunk/ByteCountChunk.h"
#include "inet/networklayer/common/L3AddressResolver.h"

Define_Module(MqttClientApp);

MqttClientApp::~MqttClientApp()
{
    cancelAndDelete(connectTimer);
    cancelAndDelete(publishTimer);
    cancelAndDelete(pingTimer);
}

void MqttClientApp::initialize(int stage)
{
    ApplicationBase::initialize(stage);

    if (stage == INITSTAGE_LOCAL) {
        // Read parameters
        clientId = par("clientId").stdstringValue();
        brokerAddress = par("brokerAddress").stdstringValue();
        brokerPort = par("brokerPort");
        publishTopic = par("publishTopic").stdstringValue();
        publishPayload = par("publishPayload").stdstringValue();
        publishInterval = par("publishInterval");
        publishQos = par("publishQos");
        publishRetain = par("publishRetain");
        keepAliveInterval = par("keepAlive");

        // Parse subscribe topics
        std::string topicsStr = par("subscribeTopics").stdstringValue();
        if (!topicsStr.empty()) {
            size_t pos = 0;
            while ((pos = topicsStr.find(',')) != std::string::npos) {
                subscribeTopics.push_back(topicsStr.substr(0, pos));
                topicsStr.erase(0, pos + 1);
            }
            if (!topicsStr.empty()) subscribeTopics.push_back(topicsStr);
        }

        // Initialize signals
        packetSentSignal = registerSignal("packetSent");
        packetReceivedSignal = registerSignal("packetReceived");
        
        // Initialize MQTT message type signals for recording
        mqttConnectSignal = registerSignal("mqttConnect");
        mqttConnackSignal = registerSignal("mqttConnack");
        mqttPublishSignal = registerSignal("mqttPublish");
        mqttPubackSignal = registerSignal("mqttPuback");
        mqttPubrecSignal = registerSignal("mqttPubrec");
        mqttPubrelSignal = registerSignal("mqttPubrel");
        mqttPubcompSignal = registerSignal("mqttPubcomp");
        mqttSubscribeSignal = registerSignal("mqttSubscribe");
        mqttSubackSignal = registerSignal("mqttSuback");
        mqttUnsubscribeSignal = registerSignal("mqttUnsubscribe");
        mqttUnsubackSignal = registerSignal("mqttUnsuback");
        mqttPingreqSignal = registerSignal("mqttPingreq");
        mqttPingrespSignal = registerSignal("mqttPingresp");
        mqttDisconnectSignal = registerSignal("mqttDisconnect");

        // Create timers
        connectTimer = new cMessage("connectTimer");
        publishTimer = new cMessage("publishTimer");
        pingTimer = new cMessage("pingTimer");

        // Setup socket callback
        socket.setCallback(this);
        socket.setOutputGate(gate("socketOut"));
    }
}

void MqttClientApp::handleStartOperation(LifecycleOperation *operation)
{
    // Resolve broker address and connect
    L3Address destAddr = L3AddressResolver().resolve(brokerAddress.c_str());
    socket.connect(destAddr, brokerPort);

    EV_INFO << "Connecting to MQTT broker at " << brokerAddress << ":" << brokerPort << endl;
}

void MqttClientApp::handleStopOperation(LifecycleOperation *operation)
{
    socket.close();
    cancelEvent(connectTimer);
    cancelEvent(publishTimer);
    cancelEvent(pingTimer);
}

void MqttClientApp::handleCrashOperation(LifecycleOperation *operation)
{
    socket.destroy();
    cancelEvent(connectTimer);
    cancelEvent(publishTimer);
    cancelEvent(pingTimer);
}

void MqttClientApp::handleMessageWhenUp(cMessage *msg)
{
    if (msg->isSelfMessage()) {
        if (msg == connectTimer) {
            sendConnect();
        }
        else if (msg == publishTimer) {
            sendPublish();
            scheduleAt(simTime() + publishInterval, publishTimer);
        }
        else if (msg == pingTimer) {
            sendPing();
            scheduleAt(simTime() + keepAliveInterval, pingTimer);
        }
    }
    else if (socket.belongsToSocket(msg)) {
        socket.processMessage(msg);
    }
    else {
        delete msg;
    }
}

void MqttClientApp::socketEstablished(TcpSocket *sock)
{
    EV_INFO << "TCP connection established, sending MQTT CONNECT" << endl;
    sendConnect();
}

void MqttClientApp::socketDataArrived(TcpSocket *sock, Packet *packet, bool urgent)
{
    emit(packetReceivedSignal, packet);
    handleMqttMessage(packet);
    delete packet;
}

void MqttClientApp::socketPeerClosed(TcpSocket *sock)
{
    EV_INFO << "MQTT broker closed connection" << endl;
    connected = false;
}

void MqttClientApp::socketClosed(TcpSocket *sock)
{
    EV_INFO << "Socket closed" << endl;
    connected = false;
}

void MqttClientApp::socketFailure(TcpSocket *sock, int code)
{
    EV_WARN << "Socket failure, code: " << code << endl;
    connected = false;
}

Packet* MqttClientApp::createMqttPacket(const char* name, int msgType, int size)
{
    auto packet = new Packet(name);
    // Use ByteCountChunk for proper packet size
    auto chunk = makeShared<ByteCountChunk>(B(size));
    packet->insertAtBack(chunk);
    return packet;
}

void MqttClientApp::sendConnect()
{
    auto packet = createMqttPacket("MQTT_CONNECT", 1, 14 + clientId.length());
    socket.send(packet);
    emit(packetSentSignal, packet);
    emit(mqttConnectSignal, 1L);

    EV_INFO << "Sent MQTT CONNECT for client: " << clientId << endl;
}

void MqttClientApp::sendPublish()
{
    if (!connected || publishTopic.empty()) return;

    int size = 4 + publishTopic.length() + publishPayload.length();
    if (publishQos > 0) size += 2; // packet ID

    auto packet = createMqttPacket("MQTT_PUBLISH", 3, size);
    socket.send(packet);
    emit(packetSentSignal, packet);
    emit(mqttPublishSignal, 1L);

    if (publishQos > 0) {
        nextPacketId++;
    }

    EV_INFO << "Published to topic: " << publishTopic << " QoS=" << publishQos << endl;
}

void MqttClientApp::sendSubscribe()
{
    for (const auto& topic : subscribeTopics) {
        int size = 4 + topic.length();
        auto packet = createMqttPacket("MQTT_SUBSCRIBE", 8, size);
        socket.send(packet);
        emit(packetSentSignal, packet);
        emit(mqttSubscribeSignal, 1L);

        EV_INFO << "Subscribed to topic: " << topic << endl;
    }
}

void MqttClientApp::sendPing()
{
    auto packet = createMqttPacket("MQTT_PINGREQ", 12, 2);
    socket.send(packet);
    emit(packetSentSignal, packet);
    emit(mqttPingreqSignal, 1L);

    EV_INFO << "Sent PING" << endl;
}

void MqttClientApp::sendPuback(int packetId)
{
    auto packet = createMqttPacket("MQTT_PUBACK", 4, 4);
    socket.send(packet);
    emit(packetSentSignal, packet);
    emit(mqttPubackSignal, 1L);
}

void MqttClientApp::sendPubrec(int packetId)
{
    auto packet = createMqttPacket("MQTT_PUBREC", 5, 4);
    socket.send(packet);
    emit(packetSentSignal, packet);
    emit(mqttPubrecSignal, 1L);
}

void MqttClientApp::sendPubrel(int packetId)
{
    auto packet = createMqttPacket("MQTT_PUBREL", 6, 4);
    socket.send(packet);
    emit(packetSentSignal, packet);
    emit(mqttPubrelSignal, 1L);
}

void MqttClientApp::sendPubcomp(int packetId)
{
    auto packet = createMqttPacket("MQTT_PUBCOMP", 7, 4);
    socket.send(packet);
    emit(packetSentSignal, packet);
    emit(mqttPubcompSignal, 1L);
}

void MqttClientApp::sendDisconnect()
{
    auto packet = createMqttPacket("MQTT_DISCONNECT", 14, 2);
    socket.send(packet);
    emit(packetSentSignal, packet);
    emit(mqttDisconnectSignal, 1L);
}

void MqttClientApp::handleMqttMessage(Packet *packet)
{
    EV_INFO << "Received MQTT message" << endl;

    // Simulate CONNACK received
    if (!connected) {
        connected = true;
        emit(mqttConnackSignal, 1L);
        EV_INFO << "MQTT connection established!" << endl;

        // Start publishing
        if (!publishTopic.empty()) {
            scheduleAt(simTime() + publishInterval, publishTimer);
        }

        // Subscribe to topics
        if (!subscribeTopics.empty()) {
            sendSubscribe();
        }

        // Start keep-alive
        scheduleAt(simTime() + keepAliveInterval, pingTimer);
    }
    else {
        // Handle other responses (PINGRESP, SUBACK, etc.)
        emit(mqttPingrespSignal, 1L);
    }
}

void MqttClientApp::finish()
{
    EV_INFO << "MQTT Client finished for: " << clientId << endl;
    ApplicationBase::finish();
}
