// config.h
#pragma once
#include <string>
#include <vector>

namespace neuro {

struct ChannelConfig {
    std::string type;      // "Na", "K", "Leak"
    std::string id;
    double max_cond;
    double rev_pot;
};

struct CompartmentConfig {
    std::string type;      // "Soma", "Dendrite", "Photoreceptor"
    std::string id;
    double capacitance;
    double rest;
    // для Dendrite
    double length = 0.0;
    double diameter = 0.0;
    // для Photoreceptor
    double sensitivity = 0.0;
    double threshold = 0.1;
};

struct NeuronConfig {
    std::string id;
    std::string soma_id;   // какой Compartment — сома
    std::vector<CompartmentConfig> parts;
};

struct SynapseConfig {
    std::string id;
    std::string post_neuron_id;   // к какому нейрону идёт
    double weight;
    double delay;
    bool excitatory;
};

struct SimConfig {
    double duration = 100.0;
    double dt = 0.01;
    std::vector<NeuronConfig> neurons;
    std::vector<SynapseConfig> synapses;
    // связи: (neuron_id, synapse_id)
    std::vector<std::pair<std::string, std::string>> connections;
};

} // namespace neuro