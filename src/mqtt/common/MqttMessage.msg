//
// Simple MQTT Messages - with QoS 2 Support
//
cplusplus {{
#include <omnetpp.h>
}}

packet MqttMessage {
    int messageType;
}

packet MqttConnect extends MqttMessage {
    string clientId;
}

packet MqttConnack extends MqttMessage {
    bool success;
}

packet MqttPublish extends MqttMessage {
    string topic;
    string payload;
    int qos = 0;
    int packetId = 0;
    bool retain = false;
}

packet MqttSubscribe extends MqttMessage {
    int packetId;
    string topic;
    int qos = 0;
}

packet MqttSuback extends MqttMessage {
    int packetId;
    int returnCode = 0;
}

packet MqttPuback extends MqttMessage {
    int packetId;
}

packet MqttPubrec extends MqttMessage {
    int packetId;
}

packet MqttPubrel extends MqttMessage {
    int packetId;
}

packet MqttPubcomp extends MqttMessage {
    int packetId;
}

packet MqttPingreq extends MqttMessage {
}

packet MqttPingresp extends MqttMessage {
}

packet MqttUnsubscribe extends MqttMessage {
    int packetId;
    string topic;
}

packet MqttUnsuback extends MqttMessage {
    int packetId;
}

packet MqttDisconnect extends MqttMessage {
}