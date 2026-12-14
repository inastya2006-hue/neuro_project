#include <iostream>
#include <iomanip>
#include <cassert>
#include <vector>
#include <memory>
#include <cmath>
#include <fstream>
#include "channels.h"
#include "compartments.h"
#include "synapses.h"
#include "neuron.h"
#include "network.h"

using namespace neuro;

void testChannels() {
    std::cout << "[TEST 1] IonChannels Polymorphism...\n";
    std::vector<std::unique_ptr<IonChannel>> channels;
    channels.push_back(std::make_unique<SodiumChannel>("Na", 120.0, 50.0));
    channels.push_back(std::make_unique<PotassiumChannel>("K", 36.0, -77.0));
    channels.push_back(std::make_unique<LeakChannel>("Leak", 0.3, -54.0));

    for (auto& ch : channels) {
        ch->update(-65.0, 0.05);
        assert(ch->getCurrentConductance() >= 0.0);
    }
    std::cout << "  OK\n";
}

void testCompartments() {
    std::cout << "[TEST 2] Compartments Polymorphism...\n";
    
    auto soma = std::make_unique<Soma>("soma", 1.0, -65.0);
    auto dend = std::make_unique<Dendrite>("dend", 1.0, -65.0, 100.0, 1.0);
    auto photo = std::make_unique<PhotoreceptorCompartment>("photo1", 1.0, -65.0, 5.0);

    std::vector<Compartment*> parts = { soma.get(), dend.get(), photo.get() };
    
    for (auto* p : parts) {
        p->update(0.1, 0.0); 
    }
    
    double current = photo->receiveLight(10.0, 1.0); 
    assert(current > 0.0); 
    
    std::cout << "  OK (Light generated current = " << current << ")\n";
}

void testSensorySynapse() {
    std::cout << "[TEST 3] Signal from Photoreceptor through Synapse...\n";
    
    PhotoreceptorCompartment photo("photo", 1.0, -65.0, 5.0);
    Soma soma("soma", 1.0, -65.0);
    ChemicalSynapse synapse("syn", &soma, 0.5, 1.0, true);
    
    photo.receiveLight(10.0, 1.0);
    synapse.notifySpike(0.0); 
    
    double syn_current = synapse.getCurrent(1.5); 
    assert(syn_current != 0.0);
    
    std::cout << "  OK (Synaptic current = " << syn_current << ")\n";
}

void testNeuronWithPhotoreceptor() {
    std::cout << "[TEST 4] Neuron with Photoreceptor input...\n";
    
    auto soma = new Soma("soma", 1.0, -65.0);
    soma->addChannel(std::make_unique<LeakChannel>("Leak", 0.3, -54.0));
    
    auto neuron = std::make_unique<Neuron>("N1", soma);
    
    auto photo = std::make_unique<PhotoreceptorCompartment>("photo", 1.0, -65.0, 5.0);
    photo->setParent(soma); 
    neuron->addPart(std::move(photo));

    neuron->update(0.1);
    
    std::cout << "  OK (Neuron successfully contains Photoreceptor)\n";
}



void testFlashSimulation() {
    std::cout << "\n[TEST 5] Flash of Light Simulation...\n";
    std::cout << "Time | Light | Current | Potential | Status\n";
    std::cout << "-----+-------+---------+-----------+--------\n";

    PhotoreceptorCompartment photo("photo", 1.0, -65.0, 5.0, 0.1);
    
    
    std::ofstream out("data.csv");
    out << "time,light,current,potential\n"; 

    double intensities[] = {0, 0, 0, 0, 10, 10, 10, 10, 0, 0, 0, 0, 0};

    for (int i = 0; i < 13; ++i) {
        double dt = 1.0; 
        double light = intensities[i];
        double current = photo.receiveLight(light, dt);
        photo.update(dt, current); 
        
        
        std::cout << std::setw(4) << i << " | "
                  << std::setw(5) << light << " | "
                  << std::fixed << std::setprecision(2) << std::setw(7) << current << " | "
                  << std::setw(9) << photo.getMembranePotential() << " | "
                  << (light > 0 ? "LIGHT ON " : "DARKNESS") << "\n";

        
        out << i << "," << light << "," << current << "," 
            << photo.getMembranePotential() << "\n";
    }
    
    out.close();
    std::cout << "  OK (Data saved to data.csv)\n";
        
}

int main() {
    std::cout << "========================================\n";
    std::cout << "  Sensory Hierarchy Tests\n";
    std::cout << "========================================\n";
    
    try {
        testChannels();
        testCompartments();
        testSensorySynapse();
        testNeuronWithPhotoreceptor();
        testFlashSimulation();
        
        std::cout << "\n========================================\n";
        std::cout << "  ALL TESTS PASSED\n";
        std::cout << "========================================\n";
    } catch (const std::exception& e) {
        std::cerr << "\nTEST FAILED: " << e.what() << "\n";
        return 1;
    }
    
    std::cout << "\nPress Enter to exit...\n";
    std::cin.get();
    return 0;
}