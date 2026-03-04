#include <iostream>
#include <string>
using namespace std;

class Vehicle
 {
protected:
    string make;
    string model;
    int year;

public:
    Vehicle(string mk, string mdl, int yr)
	 {
        make = mk;
        model = mdl;
        year = yr;
    }

    virtual double calculateRentalCost(int days) = 0;

    void displayInfo()
	 {
        cout << year << " " << make << " " << model << endl;
    }

    virtual ~Vehicle() {}
};

class Car : public Vehicle 
{
private:
    int numDoors;
    double dailyRate;

public:
    Car(string mk, string mdl, int yr, int doors, double rate)
        : Vehicle(mk, mdl, yr)
		 {
        numDoors = doors;
        dailyRate = rate;
    }

    double calculateRentalCost(int days) 
	{
        return days * dailyRate;
    }
};

class SUV : public Vehicle
 {
private:
    bool fourWheelDrive;
    double dailyRate;

public:
    SUV(string mk, string mdl, int yr, bool fwd, double rate)
        : Vehicle(mk, mdl, yr)
		 {
        fourWheelDrive = fwd;
        dailyRate = rate;
    }

    double calculateRentalCost(int days) 
	{
        if (fourWheelDrive)
            return days * (dailyRate + 20);
        else
            return days * dailyRate;
    }
};

class Truck : public Vehicle 
{
private:
    double cargoCapacity;
    double dailyRate;

public:
    Truck(string mk, string mdl, int yr, double capacity, double rate)
        : Vehicle(mk, mdl, yr)
		 {
        cargoCapacity = capacity;
        dailyRate = rate;
       }

    double calculateRentalCost(int days) 
	{
        return days * (dailyRate + cargoCapacity * 10);
    }
};

int main() 
{
    Car c("Toyota", "Corolla", 2022, 4, 50);
    SUV s("Nissan", "XTrail", 2023, true, 80);
    Truck t("Isuzu", "NSeries", 2021, 5, 100);

    cout << "CAR: ";
    c.displayInfo();
    cout << "Cost for 3 days: " << c.calculateRentalCost(3) << endl;

    cout << "\nSUV: ";
    s.displayInfo();
    cout << "Cost for 3 days: " << s.calculateRentalCost(3) << endl;

    cout << "\nTRUCK: ";
    t.displayInfo();
    cout << "Cost for 3 days: " << t.calculateRentalCost(3) << endl;

    return 0;
}