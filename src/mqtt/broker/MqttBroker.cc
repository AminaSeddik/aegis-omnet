//
// MQTT Broker Implementation - Enhanced with QoS 1, 2, Keep-Alive, Retained Messages, Wildcards, Unsubscribe, and Disconnect
//

#include "MqttBroker.h"
#include <vector>

MqttBroker::MqttBroker()
{
    port = 1883;
}

MqttBroker::~MqttBroker()
{
    clients.clear();
    subscriptions.clear();

    for (auto &retained : retainedMessages) {
        delete retained.second;
    }
    retainedMessages.clear();
}

void MqttBroker::initialize()
{
    port = par("port");
    EV << "MQTT Broker started on port " << port << "\n";
}

void MqttBroker::handleMessage(cMessage *msg)
{
    int arrivalGate = msg->getArrivalGate()->getIndex();

    if (MqttConnect *connectMsg = dynamic_cast<MqttConnect*>(msg)) {
        handleConnect(connectMsg, arrivalGate);
    }
    else if (MqttPublish *publishMsg = dynamic_cast<MqttPublish*>(msg)) {
        handlePublish(publishMsg, arrivalGate);
    }
    else if (MqttSubscribe *subscribeMsg = dynamic_cast<MqttSubscribe*>(msg)) {
        handleSubscribe(subscribeMsg, arrivalGate);
    }
    else if (MqttPuback *pubackMsg = dynamic_cast<MqttPuback*>(msg)) {
        handlePuback(pubackMsg, arrivalGate);
    }
    else if (MqttPingreq *pingreqMsg = dynamic_cast<MqttPingreq*>(msg)) {
        handlePingreq(pingreqMsg, arrivalGate);
    }
    else if (MqttPubrel *pubrelMsg = dynamic_cast<MqttPubrel*>(msg)) {
        handlePubrel(pubrelMsg, arrivalGate);
    }
    else if (MqttPubrec *pubrecMsg = dynamic_cast<MqttPubrec*>(msg)) {
        handlePubrec(pubrecMsg, arrivalGate);
    }
    else if (MqttUnsubscribe *unsubMsg = dynamic_cast<MqttUnsubscribe*>(msg)) {
        handleUnsubscribe(unsubMsg, arrivalGate);
    }
    else if (MqttDisconnect *discMsg = dynamic_cast<MqttDisconnect*>(msg)) {
        handleDisconnect(discMsg, arrivalGate);
    }

    delete msg;
}

void MqttBroker::handleConnect(MqttConnect *msg, int gateIndex)
{
    std::string clientId = msg->getClientId();
    clients[clientId] = gateIndex;

    EV << "Client connected: " << clientId << " on gate " << gateIndex << "\n";

    MqttConnack *ack = new MqttConnack("CONNACK");
    ack->setSuccess(true);
    send(ack, "gate$o", gateIndex);
}

void MqttBroker::handlePublish(MqttPublish *msg, int senderGate)
{
    std::string topic = msg->getTopic();
    std::string payload = msg->getPayload();
    int qos = msg->getQos();
    int packetId = msg->getPacketId();
    bool retain = msg->getRetain();

    EV << "Received PUBLISH - Topic: " << topic << ", Payload: " << payload
       << ", QoS: " << qos << ", PacketId: " << packetId
       << ", Retain: " << retain << "\n";

    if (qos == 1 && packetId > 0) {
        MqttPuback *ack = new MqttPuback("PUBACK");
        ack->setPacketId(packetId);
        send(ack, "gate$o", senderGate);
        EV << "Sent PUBACK for packetId: " << packetId << "\n";
    }
    else if (qos == 2 && packetId > 0) {
        MqttPubrec *rec = new MqttPubrec("PUBREC");
        rec->setPacketId(packetId);
        send(rec, "gate$o", senderGate);
        EV << "Sent PUBREC for packetId: " << packetId << "\n";
    }

    // Handle retained messages
    if (retain) {
        if (retainedMessages.find(topic) != retainedMessages.end()) {
            delete retainedMessages[topic];
        }
        retainedMessages[topic] = msg->dup();
        EV << "Stored retained message for topic: " << topic << "\n";
    }

    // Forward to subscribers with wildcard matching
    for (auto &client : clients) {
        std::string clientId = client.first;
        int clientGate = client.second;

        if (clientGate == senderGate) continue;

        if (subscriptions.find(clientId) != subscriptions.end()) {
            // Check if any subscription filter matches the topic
            for (const std::string& filter : subscriptions[clientId]) {
                if (topicMatches(filter, topic)) {
                    MqttPublish *fwd = msg->dup();
                    send(fwd, "gate$o", clientGate);
                    EV << "Forwarded to subscriber: " << clientId << " (filter: " << filter << ")\n";
                    break; // Only send once per client
                }
            }
        }
    }
}

void MqttBroker::handleSubscribe(MqttSubscribe *msg, int gateIndex)
{
    int packetId = msg->getPacketId();
    std::string topic = msg->getTopic();
    int qos = msg->getQos();

    std::string clientId;
    for (auto &client : clients) {
        if (client.second == gateIndex) {
            clientId = client.first;
            break;
        }
    }

    if (clientId.empty()) {
        EV << "ERROR: Subscribe from unknown client on gate " << gateIndex << "\n";
        return;
    }

    subscriptions[clientId].insert(topic);

    EV << "Client " << clientId << " subscribed to filter: " << topic
       << " with QoS " << qos << "\n";

    MqttSuback *ack = new MqttSuback("SUBACK");
    ack->setPacketId(packetId);
    ack->setReturnCode(qos);
    send(ack, "gate$o", gateIndex);

    EV << "Sent SUBACK to " << clientId << "\n";

    // Send retained messages that match the subscription filter
    for (auto &retained : retainedMessages) {
        if (topicMatches(topic, retained.first)) {
            MqttPublish *retainedMsg = retained.second->dup();
            send(retainedMsg, "gate$o", gateIndex);
            EV << "Sent retained message to " << clientId << " for topic: " << retained.first << "\n";
        }
    }
}

void MqttBroker::handlePuback(MqttPuback *msg, int gateIndex)
{
    int packetId = msg->getPacketId();

    std::string clientId;
    for (auto &client : clients) {
        if (client.second == gateIndex) {
            clientId = client.first;
            break;
        }
    }

    EV << "Received PUBACK from " << clientId << " for packetId: " << packetId << "\n";
}

void MqttBroker::handlePingreq(MqttPingreq *msg, int gateIndex)
{
    std::string clientId;
    for (auto &client : clients) {
        if (client.second == gateIndex) {
            clientId = client.first;
            break;
        }
    }

    EV << "Received PINGREQ from " << clientId << "\n";

    MqttPingresp *resp = new MqttPingresp("PINGRESP");
    send(resp, "gate$o", gateIndex);

    EV << "Sent PINGRESP to " << clientId << "\n";
}

void MqttBroker::handlePubrel(MqttPubrel *msg, int gateIndex)
{
    int packetId = msg->getPacketId();

    std::string clientId;
    for (auto &client : clients) {
        if (client.second == gateIndex) {
            clientId = client.first;
            break;
        }
    }

    EV << "Received PUBREL from " << clientId << " for packetId: " << packetId << "\n";

    MqttPubcomp *comp = new MqttPubcomp("PUBCOMP");
    comp->setPacketId(packetId);
    send(comp, "gate$o", gateIndex);

    EV << "Sent PUBCOMP to " << clientId << " for packetId: " << packetId << "\n";
}

void MqttBroker::handlePubrec(MqttPubrec *msg, int gateIndex)
{
    int packetId = msg->getPacketId();

    std::string clientId;
    for (auto &client : clients) {
        if (client.second == gateIndex) {
            clientId = client.first;
            break;
        }
    }

    EV << "Received PUBREC from " << clientId << " for packetId: " << packetId << "\n";

    MqttPubrel *rel = new MqttPubrel("PUBREL");
    rel->setPacketId(packetId);
    send(rel, "gate$o", gateIndex);

    EV << "Sent PUBREL to " << clientId << " for packetId: " << packetId << "\n";
}

void MqttBroker::handleUnsubscribe(MqttUnsubscribe *msg, int gateIndex)
{
    int packetId = msg->getPacketId();
    std::string topic = msg->getTopic();

    std::string clientId;
    for (auto &client : clients) {
        if (client.second == gateIndex) {
            clientId = client.first;
            break;
        }
    }

    if (clientId.empty()) {
        EV << "ERROR: Unsubscribe from unknown client on gate " << gateIndex << "\n";
        return;
    }

    // Remove subscription
    if (subscriptions.find(clientId) != subscriptions.end()) {
        subscriptions[clientId].erase(topic);
        EV << "Client " << clientId << " unsubscribed from topic: " << topic << "\n";
    }

    // Send UNSUBACK
    MqttUnsuback *ack = new MqttUnsuback("UNSUBACK");
    ack->setPacketId(packetId);
    send(ack, "gate$o", gateIndex);

    EV << "Sent UNSUBACK to " << clientId << "\n";
}

void MqttBroker::handleDisconnect(MqttDisconnect *msg, int gateIndex)
{
    std::string clientId;
    for (auto &client : clients) {
        if (client.second == gateIndex) {
            clientId = client.first;
            break;
        }
    }

    EV << "Client " << clientId << " disconnecting gracefully\n";

    // Clean up client subscriptions
    if (subscriptions.find(clientId) != subscriptions.end()) {
        subscriptions.erase(clientId);
        EV << "  - Removed all subscriptions for " << clientId << "\n";
    }

    // Remove client from connection map
    clients.erase(clientId);
    EV << "  - Removed client " << clientId << " from broker\n";
}

bool MqttBroker::topicMatches(const std::string& filter, const std::string& topic)
{
    // Exact match (no wildcards)
    if (filter == topic) {
        return true;
    }

    // Multi-level wildcard (#) - matches everything
    if (filter == "#") {
        return true;
    }

    // Parse both filter and topic by '/' delimiter
    std::vector<std::string> filterLevels;
    std::vector<std::string> topicLevels;

    // Split filter by '/'
    size_t start = 0;
    size_t end = filter.find('/');
    while (end != std::string::npos) {
        filterLevels.push_back(filter.substr(start, end - start));
        start = end + 1;
        end = filter.find('/', start);
    }
    filterLevels.push_back(filter.substr(start));

    // Split topic by '/'
    start = 0;
    end = topic.find('/');
    while (end != std::string::npos) {
        topicLevels.push_back(topic.substr(start, end - start));
        start = end + 1;
        end = topic.find('/', start);
    }
    topicLevels.push_back(topic.substr(start));

    // Match level by level
    size_t fi = 0; // filter index
    size_t ti = 0; // topic index

    while (fi < filterLevels.size() && ti < topicLevels.size()) {
        if (filterLevels[fi] == "#") {
            // Multi-level wildcard matches everything remaining
            return true;
        }
        else if (filterLevels[fi] == "+") {
            // Single-level wildcard matches any single level
            fi++;
            ti++;
        }
        else if (filterLevels[fi] == topicLevels[ti]) {
            // Exact match at this level
            fi++;
            ti++;
        }
        else {
            // No match
            return false;
        }
    }

    // Check if we consumed both filter and topic completely
    return (fi == filterLevels.size() && ti == topicLevels.size());
}
