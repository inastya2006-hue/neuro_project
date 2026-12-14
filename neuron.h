#pragma once
#include <vector>
#include <string>
#include <memory>
#include "compartments.h"

namespace neuro {

class Neuron {
private:
    std::string id_;
    Soma* soma_ = nullptr;
    std::vector<std::unique_ptr<Compartment>> parts_;
public:
    Neuron(const std::string& id, std::unique_ptr<Soma> soma)
        : id_(id), soma_(soma.get()) {
        parts_.push_back(std::move(soma));
    }

    void addPart(std::unique_ptr<Compartment> part) {
        parts_.push_back(std::move(part));
    }

    void update(double dt) {
        for (auto& p : parts_) {
            p->update(dt, 0.0);
        }
    }

    std::string getId() const { return id_; }
    Soma* getSoma() const { return soma_; }
};

}