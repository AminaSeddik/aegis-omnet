//
// MQTT Client Implementation - Enhanced with QoS 1, 2, Keep-Alive, and Retained Messages
//

#include "MqttClient.h"

MqttClient::MqttClient()
{
    publishTimer = nullptr;
    pingTimer = nullptr;
    connected = false;
    nextPacketId = 1;
    keepAliveInterval = 60;
    lastPingTime = 0;
    publishRetain = false;
}

MqttClient::~MqttClient()
{
    cancelAndDelete(publishTimer);
    cancelAndDelete(pingTimer);
}

void MqttClient::initialize()
{
    clientId = par("clientId").stdstringValue();
    publishTopic = par("publishTopic").stdstringValue();
    publishPayload = par("publishPayload").stdstringValue();
    publishInterval = par("publishInterval");
    publishQos = par("publishQos");
    publishRetain = par("publishRetain");

    const char* subTopicsParam = par("subscribeTopics").stringValue();
    if (strlen(subTopicsParam) > 0) {
        std::string topics = subTopicsParam;
        size_t pos = 0;
        while ((pos = topics.find(',')) != std::string::npos) {
            subscribeTopics.push_back(topics.substr(0, pos));
            topics.erase(0, pos + 1);
        }
        if (!topics.empty()) {
            subscribeTopics.push_back(topics);
        }
    }

    publishTimer = new cMessage("publishTimer");
    pingTimer = new cMessage("pingTimer");
    keepAliveInterval = par("keepAlive");

    EV << "MQTT Client " << clientId << " initialized (QoS " << publishQos
       << ", Retain " << publishRetain << ")\n";

    sendConnect();
}

void MqttClient::handleMessage(cMessage *msg)
{
    if (msg == publishTimer) {
        sendPublish();
        scheduleAt(simTime() + publishInterval, publishTimer);
    }
    else if (msg == pingTimer) {
        sendPing();
        scheduleAt(simTime() + keepAliveInterval, pingTimer);
    }
    else if (MqttConnack *ack = dynamic_cast<MqttConnack*>(msg)) {
        connected = true;
        EV << "Client " << clientId << " connected to broker\n";

        if (!subscribeTopics.empty()) {
            sendSubscribe();
        }

        if (!publishTopic.empty()) {
            scheduleAt(simTime() + publishInterval, publishTimer);
        }

        scheduleAt(simTime() + keepAliveInterval, pingTimer);

        delete msg;
    }
    else if (MqttSuback *ack = dynamic_cast<MqttSuback*>(msg)) {
        int packetId = ack->getPacketId();
        int returnCode = ack->getReturnCode();
        EV << "Client " << clientId << " received SUBACK - PacketId: " << packetId
           << ", ReturnCode: " << returnCode << "\n";
        delete msg;
    }
    else if (MqttPuback *ack = dynamic_cast<MqttPuback*>(msg)) {
        int packetId = ack->getPacketId();
        EV << "Client " << clientId << " received PUBACK for packetId: " << packetId << "\n";

        if (pendingPublish.find(packetId) != pendingPublish.end()) {
            delete pendingPublish[packetId];
            pendingPublish.erase(packetId);
            EV << "  - Removed from pending queue\n";
        }

        delete msg;
    }
    else if (MqttPubrec *rec = dynamic_cast<MqttPubrec*>(msg)) {
        int packetId = rec->getPacketId();
        EV << "Client " << clientId << " received PUBREC for packetId: " << packetId << "\n";

        MqttPubrel *rel = new MqttPubrel("PUBREL");
        rel->setPacketId(packetId);
        send(rel, "gate$o");
        EV << "  - Sent PUBREL for packetId: " << packetId << "\n";

        delete msg;
    }
    else if (MqttPubcomp *comp = dynamic_cast<MqttPubcomp*>(msg)) {
        int packetId = comp->getPacketId();
        EV << "Client " << clientId << " received PUBCOMP for packetId: " << packetId << "\n";

        if (pendingQoS2.find(packetId) != pendingQoS2.end()) {
            delete pendingQoS2[packetId];
            pendingQoS2.erase(packetId);
            EV << "  - QoS 2 delivery complete!\n";
        }

        delete msg;
    }
    else if (MqttPubrel *rel = dynamic_cast<MqttPubrel*>(msg)) {
        int packetId = rel->getPacketId();
        EV << "Client " << clientId << " received PUBREL for packetId: " << packetId << "\n";

        MqttPubcomp *comp = new MqttPubcomp("PUBCOMP");
        comp->setPacketId(packetId);
        send(comp, "gate$o");
        EV << "  - Sent PUBCOMP for packetId: " << packetId << "\n";

        delete msg;
    }
    else if (MqttPingresp *resp = dynamic_cast<MqttPingresp*>(msg)) {
        EV << "Client " << clientId << " received PINGRESP\n";
        lastPingTime = simTime();
        delete msg;
    }
    else if (MqttPublish *pub = dynamic_cast<MqttPublish*>(msg)) {
        int qos = pub->getQos();
        int packetId = pub->getPacketId();
        bool retain = pub->getRetain();

        EV << "Client " << clientId << " received - Topic: " << pub->getTopic()
           << ", Payload: " << pub->getPayload() << ", QoS: " << qos
           << ", Retain: " << retain << "\n";

        if (qos == 1 && packetId > 0) {
            MqttPuback *ack = new MqttPuback("PUBACK");
            ack->setPacketId(packetId);
            send(ack, "gate$o");
            EV << "  - Sent PUBACK for packetId: " << packetId << "\n";
        }
        else if (qos == 2 && packetId > 0) {
            MqttPubrec *rec = new MqttPubrec("PUBREC");
            rec->setPacketId(packetId);
            send(rec, "gate$o");
            EV << "  - Sent PUBREC for packetId: " << packetId << "\n";
        }

        delete msg;
    }
    else {
        delete msg;
    }
}

void MqttClient::sendConnect()
{
    MqttConnect *connect = new MqttConnect("CONNECT");
    connect->setClientId(clientId.c_str());
    send(connect, "gate$o");
    EV << "Client " << clientId << " sending CONNECT\n";
}

void MqttClient::sendPublish()
{
    if (!connected || publishTopic.empty()) return;

    MqttPublish *pub = new MqttPublish("PUBLISH");
    pub->setTopic(publishTopic.c_str());
    pub->setPayload(publishPayload.c_str());
    pub->setQos(publishQos);
    pub->setRetain(publishRetain);

    int packetId = 0;
    if (publishQos > 0) {
        packetId = nextPacketId++;
        pub->setPacketId(packetId);

        if (publishQos == 1) {
            pendingPublish[packetId] = pub->dup();
        } else if (publishQos == 2) {
            pendingQoS2[packetId] = pub->dup();
        }

        EV << "Client " << clientId << " published to " << publishTopic
           << ": " << publishPayload << " (QoS " << publishQos
           << ", Retain " << publishRetain << ", PacketId " << packetId << ")\n";
    } else {
        EV << "Client " << clientId << " published to " << publishTopic
           << ": " << publishPayload << " (QoS 0, Retain " << publishRetain << ")\n";
    }

    send(pub, "gate$o");
}

void MqttClient::sendSubscribe()
{
    if (!connected || subscribeTopics.empty()) return;

    for (const std::string& topic : subscribeTopics) {
        MqttSubscribe *sub = new MqttSubscribe("SUBSCRIBE");
        sub->setPacketId(nextPacketId++);
        sub->setTopic(topic.c_str());
        sub->setQos(0);

        send(sub, "gate$o");
        EV << "Client " << clientId << " subscribing to: " << topic << "\n";
    }
}

void MqttClient::sendPing()
{
    if (!connected) return;

    MqttPingreq *ping = new MqttPingreq("PINGREQ");
    send(ping, "gate$o");
    EV << "Client " << clientId << " sent PINGREQ\n";
}

void MqttClient::finish()
{
    for (auto &pending : pendingPublish) {
        delete pending.second;
    }
    pendingPublish.clear();

    for (auto &pending : pendingQoS2) {
        delete pending.second;
    }
    pendingQoS2.clear();

    EV << "Client " << clientId << " shutting down\n";
}
