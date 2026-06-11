#include <iostream>
#include <string>
#include <stdexcept>

// Just a base class for all tenants
class Tenant {
protected:
    std::string tenantName;
    int idCode;
    double rentAmount;

public:
    Tenant(std::string tName, int code, double rent) {
        setTenantName(tName);
        setIdCode(code);
        setRentAmount(rent);
    }

    std::string getTenantName() const { return tenantName; }
    int getIdCode() const { return idCode; }
    double getRentAmount() const { return rentAmount; }

    void setTenantName(const std::string& tName) {
        if (tName.empty()) {
            throw std::runtime_error("Name field is empty.");
        }
        tenantName = tName;
    }

    void setIdCode(int code) {
        if (code <= 0) {
            throw std::runtime_error("Invalid ID code.");
        }
        idCode = code;
    }

    void setRentAmount(double rent) {
        if (rent < 0) {
            throw std::runtime_error("Rent amount cannot be negative.");
        }
        rentAmount = rent;
    }

    // Pure virtual function for polymorphism
    virtual double calculateTotal() const = 0;

    virtual void showContract() const {
        std::cout << "[ID: " << idCode << "] Name: " << tenantName 
                  << " | Base Cost: $" << rentAmount << std::endl;
    }

    virtual ~Tenant() {}
};

// Child class that inherits from Tenant
class ResidentialTenant : public Tenant {
private:
    int numberOfResidents;

public:
    ResidentialTenant(std::string tName, int code, double rent, int residents)
        : Tenant(tName, code, rent) {
        setNumberOfResidents(residents);
    }

    int getNumberOfResidents() const { return numberOfResidents; }

    void setNumberOfResidents(int residents) {
        if (residents <= 0) {
            throw std::runtime_error("Number of residents must be at least 1.");
        }
        numberOfResidents = residents;
    }

    // Overriding the virtual function
    double calculateTotal() const override {
        return rentAmount; 
    }

    void showContract() const override {
        Tenant::showContract(); 
        std::cout << " -> [Type: Residential | Residents: " << numberOfResidents << "]" << std::endl;
    }
};
