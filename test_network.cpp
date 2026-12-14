#include "network.h"
#include "simulation.h"
#include <cassert>
#include <iostream>

using namespace neuro;

void testAddNeuron() {
    Network net;
    auto soma = std::make_unique<Soma>("soma", 1.0, -65.0);
    auto n = std::make_unique<Neuron>("N1", std::move(soma));
    net.addNeuron(std::move(n));
    assert(net.neuronCount() == 1);
    assert(net.getNeuron("N1") != nullptr);
    assert(net.getNeuron("N2") == nullptr);
    std::cout << "[OK] addNeuron\n";
}

void testDuplicateIdThrows() {
    Network net;
    net.addNeuron(std::make_unique<Neuron>("N1",
        std::make_unique<Soma>("s1", 1.0, -65.0)));
    bool caught = false;
    try {
        net.addNeuron(std::make_unique<Neuron>("N1",
            std::make_unique<Soma>("s2", 1.0, -65.0)));
    } catch (const std::runtime_error&) { caught = true; }
    assert(caught);
    std::cout << "[OK] duplicate id throws\n";
}

void testConnectUnknownThrows() {
    Network net;
    bool caught = false;
    try { net.connect("nope", "nope2"); }
    catch (const std::runtime_error&) { caught = true; }
    assert(caught);
    std::cout << "[OK] connect unknown throws\n";
}

void testSimulateAdvancesTime() {
    Network net;
    net.addNeuron(std::make_unique<Neuron>("N1",
        std::make_unique<Soma>("s", 1.0, -65.0)));
    net.simulate(10.0, 0.1);
    assert(net.time() > 9.9 && net.time() < 10.1);
    std::cout << "[OK] simulate advances time\n";
}

void testBuildNetwork() {
    SimConfig cfg;
    NeuronConfig nc;
    nc.id = "N1";
    CompartmentConfig soma;
    soma.type = "Soma"; soma.id = "s"; soma.capacitance = 1; soma.rest = -65;
    nc.parts = {soma};
    cfg.neurons.push_back(nc);
    auto net = buildNetwork(cfg);
    assert(net->neuronCount() == 1);
    std::cout << "[OK] buildNetwork\n";
}

int main() {
    testAddNeuron();
    testDuplicateIdThrows();
    testConnectUnknownThrows();
    testSimulateAdvancesTime();
    testBuildNetwork();
    std::cout << "ALL NETWORK TESTS PASSED\n";
    return 0;
}