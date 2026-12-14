
#pragma once
#include "config.h"
#include "network.h"
#include <memory>
#include <iostream>
#include <vector>
#include <string>

namespace neuro {

inline std::unique_ptr<Network> buildNetwork(const SimConfig& cfg) {
    auto net = std::make_unique<Network>();

    // 1. Нейроны и их отсеки
    for (const auto& nc : cfg.neurons) {
        std::unique_ptr<Soma> soma;
        std::vector<std::unique_ptr<Compartment>> other_parts;

        for (const auto& cc : nc.parts) {
            if (cc.type == "Soma") {
                soma = std::make_unique<Soma>(cc.id, cc.capacitance, cc.rest);
            } else if (cc.type == "Dendrite") {
                other_parts.push_back(std::make_unique<Dendrite>(
                    cc.id, cc.capacitance, cc.rest, cc.length, cc.diameter));
            } else if (cc.type == "Photoreceptor") {
                other_parts.push_back(std::make_unique<PhotoreceptorCompartment>(
                    cc.id, cc.capacitance, cc.rest, cc.sensitivity, cc.threshold));
            } else {
                throw std::runtime_error("Unknown compartment type: " + cc.type);
            }
        }

        if (!soma)
            throw std::runtime_error("Neuron " + nc.id + " has no Soma");

        auto neuron = std::make_unique<Neuron>(nc.id, std::move(soma));
        for (auto& p : other_parts)
            neuron->addPart(std::move(p));

        net->addNeuron(std::move(neuron));
    }

    // 2. Синапсы
    for (const auto& sc : cfg.synapses) {
        Neuron* post = net->getNeuron(sc.post_neuron_id);
        if (!post) throw std::runtime_error("Unknown post neuron: " + sc.post_neuron_id);
        
        auto syn = std::make_unique<ChemicalSynapse>(
            sc.id, post->getSoma(), sc.weight, sc.delay, sc.excitatory);
        net->addSynapse(std::move(syn));
    }

    // 3. Связи pre-neuron -> synapse
    for (const auto& [pre, syn] : cfg.connections)
        net->connect(pre, syn);

    return net;
}

} // namespace neuro