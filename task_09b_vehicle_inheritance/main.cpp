#include <iostream>
#include <string>

class Vehicle
{
protected:
    std::string label;
    int maximumSpeed;
    int wheels;

public:
    Vehicle(const std::string &vehicleLabel, int speed, int wheelCount)
    {
        label = vehicleLabel;
        maximumSpeed = speed;
        wheels = wheelCount;
    }

    virtual std::string getType() const
    {
        return "Vehicle";
    }

    virtual void displayInfo() const
    {
        std::cout << "Type: " << getType() << '\n';
        std::cout << "Label: " << label << '\n';
        std::cout << "Maximum speed: " << maximumSpeed << " units\n";
        std::cout << "Wheels: " << wheels << '\n';
    }

    virtual ~Vehicle()
    {
    }
};

class Car : public Vehicle
{
public:
    Car(const std::string &vehicleLabel, int speed)
        : Vehicle(vehicleLabel, speed, 4)
    {
    }

    std::string getType() const override
    {
        return "Car";
    }
};

class Truck : public Vehicle
{
protected:
    double loadCapacity;

public:
    Truck(const std::string &vehicleLabel, int speed, double capacity)
        : Vehicle(vehicleLabel, speed, 6)
    {
        loadCapacity = capacity;
    }

    std::string getType() const override
    {
        return "Truck";
    }

    void displayInfo() const override
    {
        Vehicle::displayInfo();
        std::cout << "Load capacity: " << loadCapacity << " units\n";
    }
};

class Aircraft : public Vehicle
{
protected:
    int maximumAltitude;

public:
    Aircraft(const std::string &vehicleLabel, int speed, int altitude)
        : Vehicle(vehicleLabel, speed, 3)
    {
        maximumAltitude = altitude;
    }

    std::string getType() const override
    {
        return "Aircraft";
    }

    void displayInfo() const override
    {
        Vehicle::displayInfo();
        std::cout << "Maximum altitude: " << maximumAltitude << " units\n";
    }
};

class Motorcycle : public Vehicle
{
public:
    Motorcycle(const std::string &vehicleLabel, int speed)
        : Vehicle(vehicleLabel, speed, 2)
    {
    }

    std::string getType() const override
    {
        return "Motorcycle";
    }
};

class Bicycle : public Vehicle
{
public:
    Bicycle(const std::string &vehicleLabel, int speed)
        : Vehicle(vehicleLabel, speed, 2)
    {
    }

    std::string getType() const override
    {
        return "Bicycle";
    }

    void displayInfo() const override
    {
        Vehicle::displayInfo();
        std::cout << "Power source: human\n";
    }
};

class FamilyCar : public Car
{
public:
    FamilyCar() : Car("Model A", 180)
    {
    }

    std::string getType() const override
    {
        return "Family car";
    }
};

class DeliveryTruck : public Truck
{
public:
    DeliveryTruck() : Truck("Model B", 120, 15)
    {
    }

    std::string getType() const override
    {
        return "Delivery truck";
    }
};

class PassengerAircraft : public Aircraft
{
public:
    PassengerAircraft() : Aircraft("Model C", 850, 12000)
    {
    }

    std::string getType() const override
    {
        return "Passenger aircraft";
    }
};

class RoadMotorcycle : public Motorcycle
{
public:
    RoadMotorcycle() : Motorcycle("Model D", 200)
    {
    }

    std::string getType() const override
    {
        return "Road motorcycle";
    }
};

int main()
{
    FamilyCar car;
    DeliveryTruck truck;
    PassengerAircraft aircraft;
    RoadMotorcycle motorcycle;
    Bicycle bicycle("Model E", 30);

    Vehicle *fleet[] = {
        &car,
        &truck,
        &aircraft,
        &motorcycle,
        &bicycle};

    for (int index = 0; index < 5; index++)
    {
        fleet[index]->displayInfo();
        std::cout << "--------------------\n";
    }

    return 0;
}
