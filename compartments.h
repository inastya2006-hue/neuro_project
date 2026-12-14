#pragma once
#include <string>
#include <vector>
#include <memory>
#include <cmath>
#include <stdexcept>
#include "channels.h"
#include "photoreceptor.h"

namespace neuro {

// Базовый отсек
class Compartment {
protected:
    std::string id_;
    double capacitance_;
    double membrane_potential_;
    std::vector<std::unique_ptr<IonChannel>> channels_;
    Compartment* parent_;

public:
    Compartment(const std::string& id, double cap, double rest)
        : id_(id), capacitance_(cap), membrane_potential_(rest), parent_(nullptr) {}
    
    virtual ~Compartment() = default;

    void addChannel(std::unique_ptr<IonChannel> ch) {
        channels_.push_back(std::move(ch));
    }

    void setParent(Compartment* p) { parent_ = p; }
    Compartment* getParent() const { return parent_; }

    virtual void update(double dt, double input_current) {
        double I_ion = 0.0;
        for (auto& c : channels_) {
            c->update(membrane_potential_, dt);
            I_ion += c->computeCurrent(membrane_potential_);
        }
        double dVdt = (input_current - I_ion) / capacitance_;
        membrane_potential_ += dVdt * dt;
    }

    double getMembranePotential() const { return membrane_potential_; }
    void setMembranePotential(double v) { membrane_potential_ = v; }
    std::string getId() const { return id_; }
};

// Сома
class Soma : public Compartment {
private:
    double threshold_;
    double after_spike_;
public:
    Soma(const std::string& id, double cap, double rest, double threshold = -55.0, double after_spike = -70.0)
        : Compartment(id, cap, rest), threshold_(threshold), after_spike_(after_spike) {}

    void checkSpike() {
        if (membrane_potential_ >= threshold_) {
            membrane_potential_ = after_spike_;
        }
    }
};

// Дендрит
class Dendrite : public Compartment {
private:
    double length_;
    double diameter_;
public:
    Dendrite(const std::string& id, double cap, double rest, double length, double diameter)
        : Compartment(id, cap, rest), length_(length), diameter_(diameter) {}
        
    double getLength() const { return length_; }
};

// Фоторецепторный отсек 
class PhotoreceptorCompartment : public Compartment {
    private:
        
        Photoreceptor receptor_; 
    
    public:
        PhotoreceptorCompartment(const std::string& id, double cap, double rest, 
                                 double sensitivity, double threshold = 0.1)
            : Compartment(id, cap, rest),
              // Инициализируем наш старый класс
              receptor_(1, Photoreceptor::Type::Rod, id, 0.0, 0.0, sensitivity, threshold) {}
    
        // Метод, который связывает старый класс с новой иерархией
        double receiveLight(double intensity, double dt) {
            
            double current = receptor_(intensity, dt);
            
           
            membrane_potential_ += current * dt;
            
            return current; 
        }
        
        // Пробрасываем геттер для тестов (чтобы посмотреть историю)
        const Photoreceptor& getReceptor() const { return receptor_; }
};

} 