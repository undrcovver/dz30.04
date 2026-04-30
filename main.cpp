#include <iostream>
#include <string>

using namespace std;

struct ITransport {
    virtual void Deliver() = 0;
    virtual void PrintModel() = 0;
    virtual ~ITransport() {} 
};

class Truck : public ITransport {
    string model;
    double price;
public:
    Truck(string mod) : model(mod), price(2000) {}

    void Deliver() override {
        cout << "Price: " << price << "\tDistance: 200km\n";
    }
    void PrintModel() override {
        cout << "Truck: " << model << endl;
    }
};

class Ship : public ITransport {
    string model;
    double price;
public:
    Ship(string mod) : model(mod), price(1000) {}

    void Deliver() override {
        cout << "Price: " << price << "\tDistance: 2000km\n";
    }
    void PrintModel() override {
        cout << "Ship: " << model << endl;
    }
};

class Plane : public ITransport {
    string model;
    string type;
    double price;
public:
    Plane(string mod, string typ) : model(mod), type(typ), price(3000) {}

    void Deliver() override {
        cout << "Price: " << price << "\tDistance: 4000km\n";
    }
    void PrintModel() override {
        cout << "Plane: " << model << " (" << type << ")" << endl;
    }
};

class Creator {
public:
    virtual ITransport* CreateTransport(string mod) = 0;
    virtual ~Creator() {}
};

class CreateTruck : public Creator {
public:
    ITransport* CreateTransport(string mod) override {
        return new Truck(mod);
    }
};

class CreateShip : public Creator {
public:
    ITransport* CreateTransport(string mod) override {
        return new Ship(mod);
    }
};

class CreatePlane : public Creator {
public:
    ITransport* CreateTransport(string mod) override {
        return new Plane(mod, "Cargo");
    }
};

int main() {
    Creator* creator = new CreateTruck();
    ITransport* transport = creator->CreateTransport("Mercedes-Benz Actros");
    transport->PrintModel();
    transport->Deliver();
    delete transport;
    delete creator;

    creator = new CreateShip();
    transport = creator->CreateTransport("Evergreen");
    transport->PrintModel();
    transport->Deliver();
    delete transport;
    delete creator;

    return 0;
}