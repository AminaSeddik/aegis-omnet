package medicaliotnetwork;

simple AIIntegration
{
    parameters:
        double windowSize @unit(s) = default(1s);
        string apiUrl = default("http://localhost:8000/predict");
    gates:
        input in;
}
