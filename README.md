# AEGIS-OMNeT

Hospital IoT network simulation for the AEGIS framework (AI-Enhanced Guardian for IoT Security), built on OMNeT++ 6.3 and the INET Framework 4.5. The simulation provides the controllable attack traffic harness used to train and evaluate the AEGIS AI ensemble.

## Contributions

1. **85-device hospital topology** — four departments (ICU, ER, Ward, OR) modelled with realistic device counts, traffic patterns, and topology. Devices include vital-sign monitors, infusion pumps, MRI/CT consoles, ventilators, EHR workstations, and clinical staff endpoints.

2. **Eight-class attack scenarios** — DDoS, DoS, ICMP_Flood, Reconnaissance, MQTT_Attack, ARP_Spoofing, Ransomware, and Data_Exfiltration, each implemented as an OMNeT++ scenario with parameterised intensity and duration. MQTT_Attack and ARP_Spoofing are held out from training and used as the zero-day evaluation set.

3. **MQTT broker and client modules** — full C++ implementation of the MQTT protocol primitives integrated into the OMNeT++ event-driven simulator, supporting the same wire format consumed by the real ESP32 nodes and Raspberry Pi gateway.

4. **Training dataset generation pipeline** — automated extraction of CICFlowMeter-equivalent network features from simulation runs, exported as CSV for AEGIS ensemble training. Per-class run scripts produce balanced training sets across the eight scenarios.

## Build and run

```bash
make                                              # compile the simulation
./MedicalIoTNetwork -u Cmdenv \
  -c <scenario> -n .:simulations:src              # run a scenario headless
opp_run -u Qtenv -c <scenario>                    # run with Qt GUI
```

Scenario configurations live in `simulations/omnetpp.ini` and the per-scenario `omnetpp_hospital_*.ini` files.

## Repository layout

```
src/                          C++ modules (MQTT broker/client, AI integration, utilities)
src/mqtt/                     MQTT protocol implementation
src/utils/                    Network stats collector, packet logger, scenario reporter
simulations/                  .ned topology files + omnetpp.ini scenario configs
python_ai/                    Training data extraction and dataset preparation scripts
dataset_final/                Generated CSV training datasets (small, sample-sized)
network_design.txt            85-device topology specification
Makefile                      OMNeT++ build configuration
```

## Prerequisites

- OMNeT++ 6.3 (or compatible 6.x)
- INET Framework 4.5
- Python 3.10+ for the training data extraction scripts

## Author

Amina Seddik (Nile University, ITCS).

## Project context

Part of the AEGIS senior project at Nile University, supervised by Dr. Noha Gamal El-Dien and Dr. Mohamed El-Helw.
Team: Amina Seddik (encryption + dashboard + hardware), Omar Moustafa (AI/ML), Mariam Basem (mitigation).

Related repositories:
- [aegis-crypto](https://github.com/AminaSeddik/aegis-crypto) — AEGIS-AEAD cryptographic library
- [AEGIS](https://github.com/AminaSeddik/AEGIS) — backend, AI ensemble, dashboard, mitigation engine
- [aegis-firmware](https://github.com/AminaSeddik/aegis-firmware) — ESP32 firmware (private)

## License

Academic use under Nile University ITCS supervision.
