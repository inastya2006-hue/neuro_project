#pragma once
#include <string>
#include <cmath>
#include "compartments.h"

namespace neuro {

class Synapse {
protected:
    std::string id_;
    Compartment* post_compartment_;
    double weight_;
    double delay_;
public:
    Synapse(const std::string& id, Compartment* post, double weight, double delay)
        : id_(id), post_compartment_(post), weight_(weight), delay_(delay) {}
    virtual ~Synapse() = default;

    virtual double getCurrent(double time) = 0;
    std::string getId() const { return id_; }
};

// Химический синапс
class ChemicalSynapse : public Synapse {
private:
    double g_syn_;
    double t_last_spike_;
    double e_rev_;
public:
    ChemicalSynapse(const std::string& id, Compartment* post, double weight, double delay, bool excitatory)
        : Synapse(id, post, weight, delay), g_syn_(0.0), t_last_spike_(-1000.0), 
          e_rev_(excitatory ? 0.0 : -80.0) {}

    void notifySpike(double time) { t_last_spike_ = time; }

    double getCurrent(double time) override {
        double t = time - t_last_spike_ - delay_;
        if (t < 0) { g_syn_ = 0.0; return 0.0; }
        
        // Альфа-функция проводимости
        g_syn_ = weight_ * (t / 5.0) * std::exp(1.0 - t / 5.0);
        return g_syn_ * (post_compartment_->getMembranePotential() - e_rev_);
    }
};

} 