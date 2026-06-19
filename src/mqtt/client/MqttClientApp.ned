//
// INET-Compatible MQTT Client Application
//
package medicaliotnetwork.mqtt.client;
import inet.applications.contract.IApp;

simple MqttClientApp like IApp
{
    parameters:
        string clientId;
        string brokerAddress;
        int brokerPort = default(1883);
        string publishTopic = default("");
        string publishPayload = default("");
        double publishInterval @unit(s) = default(5s);
        int publishQos = default(0);
        bool publishRetain = default(false);
        string subscribeTopics = default("");
        int keepAlive = default(60);
        
        @display("i=block/app");
        
        // Packet signals
        @signal[packetSent](type=inet::Packet);
        @signal[packetReceived](type=inet::Packet);
        @statistic[packetSent](title="packets sent"; record=count,"sum(packetBytes)","vector(packetBytes)");
        @statistic[packetReceived](title="packets received"; record=count,"sum(packetBytes)","vector(packetBytes)");
        
        // MQTT 14 message type signals
        @signal[mqttConnect](type=long);
        @signal[mqttConnack](type=long);
        @signal[mqttPublish](type=long);
        @signal[mqttPuback](type=long);
        @signal[mqttPubrec](type=long);
        @signal[mqttPubrel](type=long);
        @signal[mqttPubcomp](type=long);
        @signal[mqttSubscribe](type=long);
        @signal[mqttSuback](type=long);
        @signal[mqttUnsubscribe](type=long);
        @signal[mqttUnsuback](type=long);
        @signal[mqttPingreq](type=long);
        @signal[mqttPingresp](type=long);
        @signal[mqttDisconnect](type=long);
        
        // Record MQTT message types
        @statistic[mqttConnect](title="MQTT CONNECT"; record=count,vector);
        @statistic[mqttConnack](title="MQTT CONNACK"; record=count,vector);
        @statistic[mqttPublish](title="MQTT PUBLISH"; record=count,vector);
        @statistic[mqttPuback](title="MQTT PUBACK"; record=count,vector);
        @statistic[mqttPubrec](title="MQTT PUBREC"; record=count,vector);
        @statistic[mqttPubrel](title="MQTT PUBREL"; record=count,vector);
        @statistic[mqttPubcomp](title="MQTT PUBCOMP"; record=count,vector);
        @statistic[mqttSubscribe](title="MQTT SUBSCRIBE"; record=count,vector);
        @statistic[mqttSuback](title="MQTT SUBACK"; record=count,vector);
        @statistic[mqttUnsubscribe](title="MQTT UNSUBSCRIBE"; record=count,vector);
        @statistic[mqttUnsuback](title="MQTT UNSUBACK"; record=count,vector);
        @statistic[mqttPingreq](title="MQTT PINGREQ"; record=count,vector);
        @statistic[mqttPingresp](title="MQTT PINGRESP"; record=count,vector);
        @statistic[mqttDisconnect](title="MQTT DISCONNECT"; record=count,vector);
        
    gates:
        input socketIn;
        output socketOut;
}
