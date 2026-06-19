//
// MQTT Client Module - Enhanced with QoS 1 Support
//

package medicaliotnetwork.mqtt.client;

simple MqttClient
{
  parameters:
    string clientId;
    string publishTopic = default("");
    string publishPayload = default("");
    double publishInterval @unit(s) = default(5s);
    int publishQos = default(0);
    bool publishRetain = default(false);    // NEW!
    string subscribeTopics = default("");
    int keepAlive = default(60);
    @display("i=block/app");

    gates:
        inout gate;
}