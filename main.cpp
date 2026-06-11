#include <iostream>
#include <cassert>
#include "tenant.cpp"

// Basic assert tests
void runAutomatedTests() {
    ResidentialTenant resTenant("John Doe", 101, 600.0, 2);
    assert(resTenant.calculateTotal() == 600.0);
    assert(resTenant.getTenantName() == "John Doe");

    ShortTermTenant shortTenant("Alice Smith", 102, 100.0, 1, 5, 50.0);
    assert(shortTenant.calculateTotal() == 550.0);

    CommercialTenant commTenant("BizCorp", 103, 1000.0, 15.0);
    assert(commTenant.calculateTotal() == 1150.0);

    // Testing try/catch validation
    bool errorCaught = false;
    try {
        CommercialTenant invalidTenant("Broken Company", 104, -200.0, 10.0);
    } catch (const std::runtime_error& e) {
        errorCaught = true; 
    }
    assert(errorCaught == true);

    std::cout << "All tests passed!" << std::endl;
}

int main() {
    std::cout << "=== RUNNING TESTS ===" << std::endl;
    runAutomatedTests();

    std::cout << "\n=== POLYMORPHISM DEMO ===" << std::endl;
    
    // Array of pointers for polymorphism
    Tenant* rentalList[3];
    rentalList[0] = new ResidentialTenant("John Doe", 101, 600.0, 2);
    rentalList[1] = new ShortTermTenant("Alice Smith", 102, 100.0, 1, 5, 50.0);
    rentalList[2] = new CommercialTenant("BizCorp", 103, 1000.0, 15.0);

    for (int i = 0; i < 3; i++) {
        rentalList[i]->showContract();
    }

    // Freeing memory
    for (int i = 0; i < 3; i++) {
        delete rentalList[i];
    }

    return 0;
}
