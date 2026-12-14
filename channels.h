#pragma once
#include <string>
#include <cmath>
#include <stdexcept>

namespace neuro {

// Базовый абстрактный класс
class IonChannel {
protected:
    std::string id_;
    double current_conductance_;
    double max_conductance_;
    double reversal_potential_;

public:
    IonChannel(const std::string& id, double max_cond, double rev_pot)
        : id_(id), current_conductance_(0.0), max_conductance_(max_cond), reversal_potential_(rev_pot) {}
    virtual ~IonChannel() = default;

    // Чисто виртуальная функция - делает класс абстрактным
    virtual void update(double voltage, double dt) = 0;

    double computeCurrent(double voltage) const {
        return current_conductance_ * (voltage - reversal_potential_);
    }

    std::string getId() const { return id_; }
    double getCurrentConductance() const { return current_conductance_; }
    double getReversalPotential() const { return reversal_potential_; }
    
    bool operator<(const IonChannel& other) const { return id_ < other.id_; }
    bool operator==(const IonChannel& other) const { return id_ == other.id_; }
};

// Натриевый канал (наследник)
class SodiumChannel : public IonChannel {
private:
    double m_, h_;
public:
    SodiumChannel(const std::string& id, double max_cond, double rev_pot)
        : IonChannel(id, max_cond, rev_pot), m_(0.05), h_(0.6) {}

    void update(double V, double dt) override {
        // Упрощенная модель Ходжкина-Хаксли
        double am = 0.1 * (V + 40.0) / (1.0 - std::exp(-(V + 40.0) / 10.0));
        double bm = 4.0 * std::exp(-(V + 65.0) / 18.0);
        double ah = 0.07 * std::exp(-(V + 65.0) / 20.0);
        double bh = 1.0 / (1.0 + std::exp(-(V + 35.0) / 10.0));

        m_ += ((am / (am + bm)) - m_) * dt / (1.0 / (am + bm));
        h_ += ((ah / (ah + bh)) - h_) * dt / (1.0 / (ah + bh));
        
        current_conductance_ = max_conductance_ * m_ * m_ * m_ * h_;
    }
};

// Калиевый канал (наследник)
class PotassiumChannel : public IonChannel {
private:
    double n_;
public:
    PotassiumChannel(const std::string& id, double max_cond, double rev_pot)
        : IonChannel(id, max_cond, rev_pot), n_(0.3) {}

    void update(double V, double dt) override {
        double an = 0.01 * (V + 55.0) / (1.0 - std::exp(-(V + 55.0) / 10.0));
        double bn = 0.125 * std::exp(-(V + 65.0) / 80.0);
        n_ += ((an / (an + bn)) - n_) * dt / (1.0 / (an + bn));
        current_conductance_ = max_conductance_ * n_ * n_ * n_ * n_;
    }
};

// Канал утечки (наследник)
class LeakChannel : public IonChannel {
public:
    LeakChannel(const std::string& id, double max_cond, double rev_pot)
        : IonChannel(id, max_cond, rev_pot) {
        current_conductance_ = max_cond; 
    }
    void update(double, double) override {
        current_conductance_ = max_conductance_;
    }
};

} 