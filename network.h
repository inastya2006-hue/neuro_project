// network.h — контейнерный класс сети
#pragma once
#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include <stdexcept>
#include <algorithm>
#include "neuron.h"
#include "synapses.h"

namespace neuro {

class Network {
private:
    // Контейнеры: владение объектами + быстрый доступ по id
    std::vector<std::unique_ptr<Neuron>> neurons_;
    std::vector<std::unique_ptr<Synapse>> synapses_;
    std::unordered_map<std::string, Neuron*> neuron_index_;
    std::unordered_map<std::string, Synapse*> synapse_index_;

    // Синапсы, привязанные к нейрону-источнику:
    // neuron_id -> список синапсов, которые срабатывают при его спайке
    std::unordered_map<std::string, std::vector<Synapse*>> outgoing_;

    double time_ = 0.0;
    int spike_count_ = 0;

public:
    Network() = default;
    Network(const Network&) = delete;
    Network& operator=(const Network&) = delete;

   

    void addNeuron(std::unique_ptr<Neuron> n) {
        if (!n) throw std::invalid_argument("Network: null neuron");
        const std::string id = n->getId();
        if (neuron_index_.count(id))
            throw std::runtime_error("Network: duplicate neuron id: " + id);
        neuron_index_[id] = n.get();
        neurons_.push_back(std::move(n));
    }

    void addSynapse(std::unique_ptr<Synapse> s) {
        if (!s) throw std::invalid_argument("Network: null synapse");
        const std::string id = s->getId();
        if (synapse_index_.count(id))
            throw std::runtime_error("Network: duplicate synapse id: " + id);
        synapse_index_[id] = s.get();
        synapses_.push_back(std::move(s));
    }

    // Связываем синапс с нейроном-источником:
    // при спайке pre_neuron_id сработает синапс synapse_id
    void connect(const std::string& pre_neuron_id,
                 const std::string& synapse_id) {
        auto nit = neuron_index_.find(pre_neuron_id);
        if (nit == neuron_index_.end())
            throw std::runtime_error("Network: unknown neuron: " + pre_neuron_id);
        auto sit = synapse_index_.find(synapse_id);
        if (sit == synapse_index_.end())
            throw std::runtime_error("Network: unknown synapse: " + synapse_id);
        outgoing_[pre_neuron_id].push_back(sit->second);
    }

    

    Neuron* getNeuron(const std::string& id) {
        auto it = neuron_index_.find(id);
        return it == neuron_index_.end() ? nullptr : it->second;
    }

    Synapse* getSynapse(const std::string& id) {
        auto it = synapse_index_.find(id);
        return it == synapse_index_.end() ? nullptr : it->second;
    }

    size_t neuronCount() const { return neurons_.size(); }
    size_t synapseCount() const { return synapses_.size(); }
    int spikeCount() const { return spike_count_; }
    double time() const { return time_; }


    // Один шаг: обновляем все нейроны, ловим спайки, шлём их в синапсы
    void step(double dt) {
        for (auto& n : neurons_) {
            // Проверяем спайк ДО update — сома могла пересечь порог
            // на предыдущем шаге
            Soma* soma = n->getSoma();
            double before = soma ? soma->getMembranePotential() : 0.0;
            n->update(dt);
            double after = soma ? soma->getMembranePotential() : 0.0;

            // Спайк: сома сбросилась с порога на after_spike
            if (soma && after < before && before >= -55.0) {
                spike_count_++;
                auto it = outgoing_.find(n->getId());
                if (it != outgoing_.end())
                    for (Synapse* s : it->second)
                        if (auto* chem = dynamic_cast<ChemicalSynapse*>(s))
                            chem->notifySpike(time_);
            }
        }
        time_ += dt;
    }

    void simulate(double duration, double dt) {
        if (dt <= 0) throw std::invalid_argument("Network: dt must be > 0");
        double t_end = time_ + duration;
        while (time_ < t_end) step(dt);
    }

    

    struct Stats {
        size_t neurons;
        size_t synapses;
        int spikes;
        double time;
    };
    Stats stats() const {
        return {neurons_.size(), synapses_.size(), spike_count_, time_};
    }
};

} // namespace neuro