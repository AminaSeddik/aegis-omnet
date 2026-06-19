//
// MQTT Broker Module
//

package medicaliotnetwork.mqtt.broker;

simple MqttBroker
{
    parameters:
        int port = default(1883);
        @display("i=block/network2");

    gates:
        inout gate[];
}