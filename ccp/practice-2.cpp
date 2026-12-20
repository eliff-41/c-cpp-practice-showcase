#include <iostream>
#include <string>
using namespace std;

class Vehicle {
protected:
    string brand;
    string model;
    int year;

public:
    Vehicle(string brand, string model, int year)
        : brand(brand), model(model), year(year) {}

    void displayVehicle() const {
        cout << "Brand: " << brand << endl;
        cout << "Model: " << model << endl;
        cout << "Year: " << year << endl;
    }
};

class GasolineVehicle : public virtual Vehicle {
protected:
    double fuelAmount;
    double fuelConsumption;

public:
    GasolineVehicle(string brand, string model, int year, double fuelAmount, double fuelConsumption)
        : Vehicle(brand, model, year), fuelAmount(fuelAmount), fuelConsumption(fuelConsumption) {}

    double calculateFuelRange() const {
        if (fuelConsumption <= 0.0) {
            return 0.0;
        }
        return (fuelAmount / fuelConsumption) * 100.0;
    }

    void displayGasoline() const {
        cout << "Fuel Amount: " << fuelAmount << " L" << endl;
        cout << "Fuel Consumption: " << fuelConsumption << endl;
        cout << "Fuel Range: " << calculateFuelRange() << " km" << endl;
    }
};

class ElectricVehicle : public virtual Vehicle {
protected:
    double batteryCapacity;
    double batteryPercentage;
    double energyConsumption;

public:
    ElectricVehicle(string brand, string model, int year, double batteryCapacity, double batteryPercentage, double energyConsumption)
        : Vehicle(brand, model, year),
          batteryCapacity(batteryCapacity),
          batteryPercentage(batteryPercentage),
          energyConsumption(energyConsumption) {}

    double calculateElectricRange() const {
        if (energyConsumption <= 0.0) {
            return 0.0;
        }
        double remainingEnergy = batteryCapacity * (batteryPercentage / 100.0);
        return (remainingEnergy / energyConsumption) * 100.0;
    }

    void displayElectric() const {
        cout << "Battery Capacity: " << batteryCapacity << " kWh" << endl;
        cout << "Battery Percentage: " << batteryPercentage << "%" << endl;
        cout << "Energy Consumption: " << energyConsumption << endl;
        cout << "Electric Range: " << calculateElectricRange() << " km" << endl;
    }
};

class HybridVehicle : public ElectricVehicle, public GasolineVehicle {
private:
    string drivingMode;

public:
    HybridVehicle(string brand, string model, int year,
                  double fuelAmount, double fuelConsumption,
                  double batteryCapacity, double batteryPercentage, double energyConsumption,
                  string drivingMode)
        : Vehicle(brand, model, year),
          ElectricVehicle(brand, model, year, batteryCapacity, batteryPercentage, energyConsumption),
          GasolineVehicle(brand, model, year, fuelAmount, fuelConsumption),
          drivingMode(drivingMode) {}

    double calculateTotalRange() const {
        return calculateFuelRange() + calculateElectricRange();
    }

    double calculateAvailableRange() const {
        if (drivingMode == "Gasoline") {
            return calculateFuelRange();
        }
        if (drivingMode == "Electric") {
            return calculateElectricRange();
        }
        return calculateTotalRange();
    }

    void displayHybrid() const {
        displayVehicle();
        displayGasoline();
        displayElectric();
        cout << "Driving Mode: " << drivingMode << endl;
        cout << "Total Range: " << calculateTotalRange() << " km" << endl;
        cout << "Available Range: " << calculateAvailableRange() << " km" << endl;
    }
};

int main() {
    HybridVehicle prius("Toyota", "Prius", 2025, 30, 5, 20, 80, 16, "Hybrid");
    prius.displayHybrid();

    return 0;
}
