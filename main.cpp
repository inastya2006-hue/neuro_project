
#include <fstream>
#include <sstream>
#include <string>
#include "config.h"
#include "simulation.h"

using namespace neuro;

// Минимальный парсер аргументов (без JSON-библиотек)
static SimConfig parseArgs(int argc, char** argv) {
    SimConfig cfg;
    for (int i = 1; i + 1 < argc; ++i) {
        std::string k = argv[i];
        if      (k == "--duration") cfg.duration = std::stod(argv[i+1]);
        else if (k == "--dt")       cfg.dt       = std::stod(argv[i+1]);
    }
    // Демо-сеть: один нейрон-фоторецептор + сома
    NeuronConfig nc;
    nc.id = "N1";
    nc.soma_id = "soma";
    CompartmentConfig soma;
    soma.type = "Soma"; soma.id = "soma";
    soma.capacitance = 1.0; soma.rest = -65.0;
    CompartmentConfig photo;
    photo.type = "Photoreceptor"; photo.id = "photo";
    photo.capacitance = 1.0; photo.rest = -65.0;
    photo.sensitivity = 5.0; photo.threshold = 0.1;
    nc.parts = {soma, photo};
    cfg.neurons.push_back(nc);
    return cfg;
}

int main(int argc, char** argv) {
    try {
        SimConfig cfg = parseArgs(argc, argv);
        auto net = buildNetwork(cfg);

        std::cout << "time,potential,spikes\n";
        const int steps = static_cast<int>(cfg.duration / cfg.dt) + 1;
        for (int i = 0; i < steps; ++i) {
            net->step(cfg.dt);
            Neuron* n = net->getNeuron("N1");
            std::cout << net->time() << ","
                      << n->getSoma()->getMembranePotential() << ","
                      << net->spikeCount() << "\n";
        }

        auto st = net->stats();
        std::cerr << "Done: neurons=" << st.neurons
                  << " synapses=" << st.synapses
                  << " spikes=" << st.spikes << "\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}