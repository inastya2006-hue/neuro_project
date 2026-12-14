#include "Photoreceptor.h"
#include "photoreceptor.h"
#include <iostream>
#include <cassert>
#include <cmath>
#include <sstream>

using namespace neuro;

bool approx(double a, double b, double eps = 1e-6) {
    return std::abs(a - b) < eps;
}



// Тест 2: подпороговый стимул
void testSubThreshold() {
    std::cout << "[TEST 2] Sub-threshold stimulus...\n";

    Photoreceptor pr(1, Photoreceptor::Type::Rod, "rod_1",
        0.0, 0.0, 5.0, 1.0, 100.0);

    double current = pr(0.5);
    assert(approx(current, 0.0));
    assert(!pr.isActive());
    assert(pr.getActivationCount() == 0);

    std::cout << "  OK (current = " << current << ")\n";
}

//Тест 3: надпороговый стимул
void testAboveThreshold() {
    std::cout << "[TEST 3] Above-threshold stimulus...\n";

    // adaptation_rate = 0 — чтобы исключить влияние адаптации
    Photoreceptor pr(1, Photoreceptor::Type::Rod, "rod_1",
        0.0, 0.0, 5.0, 0.1, 1000.0, 1000, 0.0);

    double current = pr(10.0);
    assert(current > 0.0);
    assert(pr.isActive());
    assert(pr.getActivationCount() == 1);

    double expected = 5.0 * std::log(11.0);
    assert(approx(current, expected, 1e-3));

    std::cout << "  OK (current = " << current
        << ", expected = " << expected << ")\n";
}

// Тест 4: насыщение
void testSaturation() {
    std::cout << "[TEST 4] Saturation...\n";

    Photoreceptor pr(1, Photoreceptor::Type::Cone, "cone_1",
        0.0, 0.0, 100.0, 0.0, 10.0, 10000, 0.0);

    double current = pr(1e6);
    assert(approx(current, 10.0, 1e-3));

    std::cout << "  OK (current = " << current << ")\n";
}

// Тест 5: адаптация
void testAdaptation() {
    std::cout << "[TEST 5] Adaptation...\n";

    Photoreceptor pr(1, Photoreceptor::Type::Rod, "rod_1",
        0.0, 0.0, 5.0, 0.1, 1000.0, 1000, 0.1);

    double c1 = pr(10.0, 1.0);
    double c2 = pr(10.0, 1.0);
    double c3 = pr(10.0, 1.0);
    double c4 = pr(10.0, 1.0);

    assert(c4 < c1);
    std::cout << "  OK (c1=" << c1 << ", c4=" << c4 << ")\n";

    pr.resetAdaptation();
    assert(approx(pr.getAdaptationLevel(), 0.0));
    std::cout << "  OK (reset adaptation)\n";
}

// Тест 6: оператор []
void testIndexOperator() {
    std::cout << "[TEST 6] operator[]...\n";

    Photoreceptor pr(1, Photoreceptor::Type::Rod, "rod_1",
        0.0, 0.0, 5.0, 0.1, 1000.0);

    pr(10.0);
    assert(approx(pr[0], 10.0));
    assert(pr[1] > 0.0);
    assert(approx(pr[2], 1.0));

    bool caught = false;
    try { pr[42]; }
    catch (const std::out_of_range&) { caught = true; }
    assert(caught);

    std::cout << "  OK\n";
}

//  Тест 7: сравнение
void testComparison() {
    std::cout << "[TEST 7] Comparison...\n";

    Photoreceptor a(1, Photoreceptor::Type::Rod, "a", 0, 0, 1.0);
    Photoreceptor b(2, Photoreceptor::Type::Rod, "b", 0, 0, 1.0);
    Photoreceptor c(1, Photoreceptor::Type::Cone, "c", 0, 0, 1.0);

    assert(a < b);
    assert(!(b < a));
    assert(a == c);
    assert(a <= c);
    assert(a <= b);

    std::cout << "  OK\n";
}

// Тест 8: история и CSV 
void testHistory() {
    std::cout << "[TEST 8] History and CSV...\n";

    Photoreceptor pr(1, Photoreceptor::Type::Rod, "rod_1",
        0.0, 0.0, 5.0, 0.1, 1000.0, 5);

    for (int i = 0; i < 10; ++i)
        pr(static_cast<double>(i));

    assert(pr.getHistorySize() == 5);

    std::string csv = pr.historyToCSV();
    assert(csv.find("step,intensity,current") != std::string::npos);

    std::cout << "  OK (history size = " << pr.getHistorySize() << ")\n";
    std::cout << "  CSV preview:\n" << csv << "\n";
}

// Тест 9: вывод в поток 
void testStreamOutput() {
    std::cout << "[TEST 9] Stream output...\n";

    Photoreceptor pr(42, Photoreceptor::Type::Cone, "cone_42",
        1.5, 2.5, 3.0, 0.1, 100.0);
    pr(5.0);

    std::ostringstream os;
    os << pr;
    std::string s = os.str();

    assert(s.find("Photoreceptor#42") != std::string::npos);
    assert(s.find("cone_42") != std::string::npos);
    assert(s.find("(Cone)") != std::string::npos);

    std::cout << "  Output: " << s << "\n";
    std::cout << "  OK\n";
}

//Тест 10: полная симуляция
void testFullSimulation() {
    std::cout << "[TEST 10] Full simulation...\n";

    Photoreceptor pr(1, Photoreceptor::Type::Rod, "rod_1",
        0.0, 0.0, 10.0, 0.1, 1000.0, 1000, 0.05);

    // Каждый переход из темноты в свет даёт новую активацию.
    double intensities[] = {
        0.0, 0.0,        
        1.0, 1.0,        
        0.0, 0.0,        
        50.0, 50.0,      
        0.0, 0.0        
    };
    const int N = sizeof(intensities) / sizeof(intensities[0]);

    std::cout << "  Simulating " << N << " steps...\n";
    for (int i = 0; i < N; ++i) {
        double I = pr(intensities[i], 1.0);
        std::cout << "    step " << i
            << ": intensity=" << intensities[i]
            << " -> current=" << I
            << " active=" << (pr.isActive() ? "yes" : "no")
            << "\n";
    }

    // За сценарий должно быть минимум 2 активации:
    // одна на слабом свете, вторая на ярком.
    assert(pr.getActivationCount() >= 2);

    std::cout << "  OK (activations = " << pr.getActivationCount() << ")\n";
}


int main() {

    std::cout << "  Photoreceptor Unit Tests\n";

    try {
        
        testSubThreshold();
        testAboveThreshold();
        testSaturation();
        testAdaptation();
        testIndexOperator();
        testComparison();
        testHistory();
        testStreamOutput();
        testFullSimulation();

        std::cout << "  ALL TESTS PASSED\n";
    
    }
    catch (const std::exception& e) {
        std::cerr << "\nTEST FAILED: " << e.what() << "\n";
        return 1;
    }
    return 0;
}