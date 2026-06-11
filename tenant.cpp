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

// Short-term resident 
class ShortTermTenant : public ResidentialTenant {
private:
    int stayDays;
    double cleaningCost;

public:
    ShortTermTenant(std::string tName, int code, double rentPerDay, int residents, int days, double cleaning)
        : ResidentialTenant(tName, code, rentPerDay, residents) {
        setStayDays(days);
        setCleaningCost(cleaning);
    }

    int getStayDays() const { return stayDays; }
    double getCleaningCost() const { return cleaningCost; }

    void setStayDays(int days) {
        if (days <= 0) {
            throw std::runtime_error("Stay duration must be at least 1 day.");
        }
        stayDays = days;
    }

    void setCleaningCost(double cleaning) {
        if (cleaning < 0) {
            throw std::runtime_error("Cleaning cost cannot be negative.");
        }
        cleaningCost = cleaning;
    }

    //daily rent * days + cleaning fee
    double calculateTotal() const override {
        return (rentAmount * stayDays) + cleaningCost;
    }

    void showContract() const override {
        Tenant::showContract();
        std::cout << " -> [Type: Short-Term | Days: " << stayDays 
                  << " | Total Bill: $" << calculateTotal() << "]" << std::endl;
    }
};

// Commercial tenant for business
class CommercialTenant : public Tenant {
private:
    double taxPercent;

public:
    CommercialTenant(std::string tName, int code, double rent, double tax)
        : Tenant(tName, code, rent) {
        setTaxPercent(tax);
    }

    double getTaxPercent() const { return taxPercent; }

    void setTaxPercent(double tax) {
        if (tax < 0 || tax > 100) {
            throw std::runtime_error("Tax percent must be between 0 and 100.");
        }
        taxPercent = tax;
    }

    // base rent + tax percentage
    double calculateTotal() const override {
        return rentAmount + (rentAmount * taxPercent / 100.0);
    }

    void showContract() const override {
        Tenant::showContract();
        std::cout << " -> [Type: Commercial | Tax: " << taxPercent 
                  << "% | Total Bill: $" << calculateTotal() << "]" << std::endl;
    }
};
