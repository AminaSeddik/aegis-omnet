package medicaliotnetwork.simulations;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.inet.StandardHost;
import inet.node.inet.Router;
import inet.node.inet.WirelessHost;
import inet.node.wireless.AccessPoint;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211ScalarRadioMedium;
import inet.node.ethernet.Eth100M;
import inet.node.ethernet.Eth1G;
import medicaliotnetwork.utils.NetworkStatsCollector;
import medicaliotnetwork.utils.ScenarioReporter;

network HospitalNetwork
{
    parameters:
        @display("bgb=1800,1400;bgg=100,1,grey95");

    submodules:
        configurator: Ipv4NetworkConfigurator {
            @display("p=50,50");
        }

        // AI Stats Collector
        statsCollector: NetworkStatsCollector {
            @display("p=50,200");
        }

        radioMedium: Ieee80211ScalarRadioMedium {
            @display("p=50,150");
        }

        // ==================== CORE INFRASTRUCTURE ====================
        firewall: Router {
            @display("p=900,100;i=device/firewall");
        }

        coreRouter: Router {
            @display("p=900,200;i=abstract/router");
        }

        // ==================== ICU ZONE (25 devices) ====================
        icu_Switch: Router {
            @display("p=200,300;i=device/switch");
        }

        icu_AccessPoint: AccessPoint {
            @display("p=200,400");
        }

        ventilator_ICU_1: WirelessHost { @display("p=100,500"); }
        ventilator_ICU_2: WirelessHost { @display("p=150,500"); }
        ventilator_ICU_3: WirelessHost { @display("p=200,500"); }
        ventilator_ICU_4: WirelessHost { @display("p=250,500"); }
        ventilator_ICU_5: WirelessHost { @display("p=300,500"); }

        ecg_ICU_1: WirelessHost { @display("p=100,570"); }
        ecg_ICU_2: WirelessHost { @display("p=150,570"); }
        ecg_ICU_3: WirelessHost { @display("p=200,570"); }
        ecg_ICU_4: WirelessHost { @display("p=250,570"); }
        ecg_ICU_5: WirelessHost { @display("p=300,570"); }

        multiParam_ICU_1: WirelessHost { @display("p=100,640"); }
        multiParam_ICU_2: WirelessHost { @display("p=150,640"); }
        multiParam_ICU_3: WirelessHost { @display("p=200,640"); }
        multiParam_ICU_4: WirelessHost { @display("p=250,640"); }
        multiParam_ICU_5: WirelessHost { @display("p=300,640"); }

        infusionPump_ICU_1: WirelessHost { @display("p=100,710"); }
        infusionPump_ICU_2: WirelessHost { @display("p=150,710"); }
        infusionPump_ICU_3: WirelessHost { @display("p=200,710"); }
        infusionPump_ICU_4: WirelessHost { @display("p=250,710"); }
        infusionPump_ICU_5: WirelessHost { @display("p=300,710"); }

        bp_ICU_1: WirelessHost { @display("p=100,780"); }
        bp_ICU_2: WirelessHost { @display("p=150,780"); }
        bp_ICU_3: WirelessHost { @display("p=200,780"); }
        bp_ICU_4: WirelessHost { @display("p=250,780"); }
        bp_ICU_5: WirelessHost { @display("p=300,780"); }

        // ==================== EMERGENCY ROOM (20 devices) ====================
        er_Switch: Router {
            @display("p=500,300;i=device/switch");
        }

        er_AccessPoint: AccessPoint {
            @display("p=500,400");
        }

        defibrillator_ER_1: WirelessHost { @display("p=400,500"); }
        defibrillator_ER_2: WirelessHost { @display("p=450,500"); }
        defibrillator_ER_3: WirelessHost { @display("p=500,500"); }
        defibrillator_ER_4: WirelessHost { @display("p=550,500"); }

        ecg_ER_1: WirelessHost { @display("p=400,570"); }
        ecg_ER_2: WirelessHost { @display("p=450,570"); }
        ecg_ER_3: WirelessHost { @display("p=500,570"); }
        ecg_ER_4: WirelessHost { @display("p=550,570"); }

        vitalSigns_ER_1: WirelessHost { @display("p=400,640"); }
        vitalSigns_ER_2: WirelessHost { @display("p=450,640"); }
        vitalSigns_ER_3: WirelessHost { @display("p=500,640"); }
        vitalSigns_ER_4: WirelessHost { @display("p=550,640"); }

        ultrasound_ER_1: WirelessHost { @display("p=400,710"); }
        ultrasound_ER_2: WirelessHost { @display("p=450,710"); }

        oxygen_ER_1: WirelessHost { @display("p=500,710"); }
        oxygen_ER_2: WirelessHost { @display("p=550,710"); }
        oxygen_ER_3: WirelessHost { @display("p=600,710"); }

        infusionPump_ER_1: WirelessHost { @display("p=400,780"); }
        infusionPump_ER_2: WirelessHost { @display("p=450,780"); }
        infusionPump_ER_3: WirelessHost { @display("p=500,780"); }

        // ==================== GENERAL WARD (20 devices) ====================
        ward_Switch: Router {
            @display("p=800,300;i=device/switch");
        }

        ward_AccessPoint: AccessPoint {
            @display("p=800,400");
        }

        patientMonitor_Ward_1: WirelessHost { @display("p=700,500"); }
        patientMonitor_Ward_2: WirelessHost { @display("p=750,500"); }
        patientMonitor_Ward_3: WirelessHost { @display("p=800,500"); }
        patientMonitor_Ward_4: WirelessHost { @display("p=850,500"); }
        patientMonitor_Ward_5: WirelessHost { @display("p=700,570"); }
        patientMonitor_Ward_6: WirelessHost { @display("p=750,570"); }
        patientMonitor_Ward_7: WirelessHost { @display("p=800,570"); }
        patientMonitor_Ward_8: WirelessHost { @display("p=850,570"); }

        tempSensor_Ward_1: WirelessHost { @display("p=700,640"); }
        tempSensor_Ward_2: WirelessHost { @display("p=750,640"); }
        tempSensor_Ward_3: WirelessHost { @display("p=800,640"); }
        tempSensor_Ward_4: WirelessHost { @display("p=850,640"); }

        heartRate_Ward_1: WirelessHost { @display("p=700,710"); }
        heartRate_Ward_2: WirelessHost { @display("p=750,710"); }
        heartRate_Ward_3: WirelessHost { @display("p=800,710"); }
        heartRate_Ward_4: WirelessHost { @display("p=850,710"); }

        glucose_Ward_1: WirelessHost { @display("p=700,780"); }
        glucose_Ward_2: WirelessHost { @display("p=750,780"); }

        respiration_Ward_1: WirelessHost { @display("p=800,780"); }
        respiration_Ward_2: WirelessHost { @display("p=850,780"); }

        // ==================== OPERATING ROOM (10 devices) ====================
        or_Switch: Router {
            @display("p=1100,300;i=device/switch");
        }

        or_AccessPoint: AccessPoint {
            @display("p=1100,400");
        }

        anesthesia_OR_1: WirelessHost { @display("p=1000,500"); }
        anesthesia_OR_2: WirelessHost { @display("p=1050,500"); }
        anesthesia_OR_3: WirelessHost { @display("p=1100,500"); }

        surgicalMonitor_OR_1: WirelessHost { @display("p=1000,570"); }
        surgicalMonitor_OR_2: WirelessHost { @display("p=1050,570"); }
        surgicalMonitor_OR_3: WirelessHost { @display("p=1100,570"); }

        vitalSigns_OR_1: WirelessHost { @display("p=1000,640"); }
        vitalSigns_OR_2: WirelessHost { @display("p=1050,640"); }

        electrosurgical_OR_1: WirelessHost { @display("p=1100,640"); }
        electrosurgical_OR_2: WirelessHost { @display("p=1150,640"); }

        // ==================== DATA CENTER (10 servers) ====================
        dc_Switch: Router {
            @display("p=1400,300;i=device/switch");
        }

        mqttBroker: StandardHost { @display("p=1300,400;i=device/server"); }
        medicalDataServer: StandardHost { @display("p=1350,400;i=device/server"); }
        databaseServer: StandardHost { @display("p=1400,400;i=device/server"); }
        backupServer: StandardHost { @display("p=1450,400;i=device/server"); }
        pacs_Server: StandardHost { @display("p=1500,400;i=device/server"); }
        analyticsServer: StandardHost { @display("p=1300,470;i=device/server"); }
        authServer: StandardHost { @display("p=1350,470;i=device/server"); }
        logServer: StandardHost { @display("p=1400,470;i=device/server"); }
        hl7_Server: StandardHost { @display("p=1450,470;i=device/server"); }
        apiGateway: StandardHost { @display("p=1500,470;i=device/server"); }

        // ==================== ATTACKERS ====================
        attacker_DDoS: StandardHost { @display("p=1000,100;i=status/stop"); }
        attacker_Ransomware: StandardHost { @display("p=1100,100;i=status/stop"); }
        attacker_ICMP: StandardHost { @display("p=1200,100;i=status/stop"); }
        attacker_DoS: StandardHost { @display("p=1300,100;i=status/stop"); }
        attacker_Reconnaissance: StandardHost { @display("p=1400,100;i=status/stop"); }
        attacker_DataExfil: StandardHost { @display("p=1500,100;i=status/stop"); }
        attacker_MQTT: StandardHost { @display("p=1000,200;i=status/stop"); }
        attacker_ARP: StandardHost { @display("p=1100,200;i=status/stop"); }
        compromised_ICU: WirelessHost { @display("p=350,500;i=status/excl"); }
        compromised_ER: WirelessHost { @display("p=650,500;i=status/excl"); }
        compromised_Ward: WirelessHost { @display("p=900,500;i=status/excl"); }
        scenarioReporter: ScenarioReporter { @display("p=100,200;i=block/control"); }

    connections:
        // Core connections
        firewall.ethg++ <--> Eth1G <--> coreRouter.ethg++;

        // Zone switches to core router
        coreRouter.ethg++ <--> Eth1G <--> icu_Switch.ethg++;
        coreRouter.ethg++ <--> Eth1G <--> er_Switch.ethg++;
        coreRouter.ethg++ <--> Eth1G <--> ward_Switch.ethg++;
        coreRouter.ethg++ <--> Eth1G <--> or_Switch.ethg++;
        coreRouter.ethg++ <--> Eth1G <--> dc_Switch.ethg++;

        // Access points to zone switches
        icu_Switch.ethg++ <--> Eth100M <--> icu_AccessPoint.ethg++;
        er_Switch.ethg++ <--> Eth100M <--> er_AccessPoint.ethg++;
        ward_Switch.ethg++ <--> Eth100M <--> ward_AccessPoint.ethg++;
        or_Switch.ethg++ <--> Eth100M <--> or_AccessPoint.ethg++;

        // Data Center servers to DC switch
        dc_Switch.ethg++ <--> Eth1G <--> mqttBroker.ethg++;
        dc_Switch.ethg++ <--> Eth1G <--> medicalDataServer.ethg++;
        dc_Switch.ethg++ <--> Eth1G <--> databaseServer.ethg++;
        dc_Switch.ethg++ <--> Eth1G <--> backupServer.ethg++;
        dc_Switch.ethg++ <--> Eth1G <--> pacs_Server.ethg++;
        dc_Switch.ethg++ <--> Eth1G <--> analyticsServer.ethg++;
        dc_Switch.ethg++ <--> Eth1G <--> authServer.ethg++;
        dc_Switch.ethg++ <--> Eth1G <--> logServer.ethg++;
        dc_Switch.ethg++ <--> Eth1G <--> hl7_Server.ethg++;
        dc_Switch.ethg++ <--> Eth1G <--> apiGateway.ethg++;

        // External attackers to firewall
        attacker_DDoS.ethg++ <--> Eth100M <--> firewall.ethg++;
        attacker_Ransomware.ethg++ <--> Eth100M <--> firewall.ethg++;
        attacker_ICMP.ethg++ <--> Eth100M <--> firewall.ethg++;
        attacker_MQTT.ethg++ <--> Eth100M <--> firewall.ethg++;
        attacker_ARP.ethg++ <--> Eth100M <--> firewall.ethg++;
}
