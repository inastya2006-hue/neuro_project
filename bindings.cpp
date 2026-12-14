
// bindings.cpp — Python-обёртка C++ ядра (этап 7)
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include "config.h"
#include "simulation.h"
#include "network.h"

namespace py = pybind11;
using namespace neuro;

PYBIND11_MODULE(neuro_core, m) {
    m.doc() = "NeuroDynamics C++ core (этап 7)";

    // ---- Конфигурация ----
    py::class_<CompartmentConfig>(m, "CompartmentConfig")
        .def(py::init<>())
        .def_readwrite("type",        &CompartmentConfig::type)
        .def_readwrite("id",          &CompartmentConfig::id)
        .def_readwrite("capacitance", &CompartmentConfig::capacitance)
        .def_readwrite("rest",        &CompartmentConfig::rest)
        .def_readwrite("length",      &CompartmentConfig::length)
        .def_readwrite("diameter",    &CompartmentConfig::diameter)
        .def_readwrite("sensitivity", &CompartmentConfig::sensitivity)
        .def_readwrite("threshold",   &CompartmentConfig::threshold);

    py::class_<NeuronConfig>(m, "NeuronConfig")
        .def(py::init<>())
        .def_readwrite("id",      &NeuronConfig::id)
        .def_readwrite("soma_id", &NeuronConfig::soma_id)
        .def_readwrite("parts",   &NeuronConfig::parts);

    py::class_<SynapseConfig>(m, "SynapseConfig")
        .def(py::init<>())
        .def_readwrite("id",             &SynapseConfig::id)
        .def_readwrite("post_neuron_id", &SynapseConfig::post_neuron_id)
        .def_readwrite("weight",         &SynapseConfig::weight)
        .def_readwrite("delay",          &SynapseConfig::delay)
        .def_readwrite("excitatory",     &SynapseConfig::excitatory);

    py::class_<SimConfig>(m, "SimConfig")
        .def(py::init<>())
        .def_readwrite("duration",    &SimConfig::duration)
        .def_readwrite("dt",          &SimConfig::dt)
        .def_readwrite("neurons",     &SimConfig::neurons)
        .def_readwrite("synapses",    &SimConfig::synapses)
        .def_readwrite("connections", &SimConfig::connections);

    // ---- Сеть ----
    py::class_<Network, std::unique_ptr<Network>>(m, "Network")
        .def("step",         &Network::step)
        .def("simulate",     &Network::simulate)
        .def("time",         &Network::time)
        .def("spikeCount",   &Network::spikeCount)
        .def("neuronCount",  &Network::neuronCount)
        .def("synapseCount", &Network::synapseCount)
        .def("getSomaPotential", [](Network& net, const std::string& id) -> double {
            Neuron* n = net.getNeuron(id);
            if (!n || !n->getSoma()) return 0.0;
            return n->getSoma()->getMembranePotential();
        });

    // ---- Фабрика ----
    m.def("buildNetwork", &buildNetwork, "Собрать сеть из конфига");
}