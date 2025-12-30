#include <iostream>
#include <vector>
#include <string>
using namespace std;

//////////////////////////
// 1️⃣ Singleton Pattern //
//////////////////////////
class Logger {
private:
    static Logger* instance;
    Logger() {}
public:
    static Logger* getInstance() {
        if (!instance) instance = new Logger();
        return instance;
    }
    void log(const string& msg) { cout << "[LOG]: " << msg << endl; }
};
Logger* Logger::instance = nullptr;

//////////////////////////
// 2️⃣ Factory Pattern   //
//////////////////////////
class Beverage {
public:
    virtual string getName() = 0;
    virtual double cost() = 0;
    virtual ~Beverage() {}
};

class Coffee : public Beverage {
public:
    string getName() override { return "Coffee"; }
    double cost() override { return 5.0; }
};

class Tea : public Beverage {
public:
    string getName() override { return "Tea"; }
    double cost() override { return 3.0; }
};

class BeverageFactory {
public:
    static Beverage* createBeverage(const string& type) {
        if (type == "coffee") return new Coffee();
        if (type == "tea") return new Tea();
        return nullptr;
    }
};

//////////////////////////
// 3️⃣ Builder Pattern   //
//////////////////////////
class BeverageBuilder {
protected:
    Beverage* beverage;
    string extra; // extra customization
public:
    BeverageBuilder(Beverage* b) : beverage(b) {}
    BeverageBuilder* addExtra(const string& e) { extra = e; return this; }
    Beverage* build() { 
        string msg;
        if (extra != "") msg = beverage->getName() + " with " + extra + " built";
        else msg = beverage->getName() + " built";
        
        Logger::getInstance()->log(msg);
        return beverage; 
    }
    string getExtra() { return extra; }
};

//////////////////////////
// 4️⃣ Decorator Pattern //
//////////////////////////
class BeverageDecorator : public Beverage {
protected:
    Beverage* beverage;
public:
    BeverageDecorator(Beverage* b) : beverage(b) {}
    virtual ~BeverageDecorator() { delete beverage; }
};

class MilkDecorator : public BeverageDecorator {
public:
    MilkDecorator(Beverage* b) : BeverageDecorator(b) {}
    string getName() override { return beverage->getName() + " + Milk"; }
    double cost() override { return beverage->cost() + 1.0; }
};

//////////////////////////
// 5️⃣ Observer Pattern  //
//////////////////////////
class Observer {
public:
    virtual void update(const string& message) = 0;
    virtual ~Observer() {}
};

class Customer : public Observer {
    string name;
public:
    Customer(string n) : name(n) {}
    void update(const string& message) override { 
        cout << name << " received notification: " << message << endl; 
    }
};

class Cafe {
    vector<Observer*> customers; 
public:
    void attach(Observer* c) { customers.push_back(c); }
    void notify(const string& message) {
        for (auto c : customers) c->update(message);
    }
};

//////////////////////////
//         Main         //
//////////////////////////
int main() {
    // Singleton Logger
    Logger::getInstance()->log("Cafe system started");

    // Observer - Customers subscribe to cafe
    Cafe cafe;
    Customer c1("Alice"), c2("Bob");
    cafe.attach(&c1);
    cafe.attach(&c2);

    // Factory creates base beverages
    Beverage* coffee = BeverageFactory::createBeverage("coffee");
    Beverage* tea = BeverageFactory::createBeverage("tea");

    if (!coffee || !tea) {
        cerr << "Failed to create beverages!" << endl;
        return 1;
    }

    // Builder adds customization
    BeverageBuilder builder1(coffee);
    builder1.addExtra("Chocolate");
    Beverage* bev1 = builder1.build(); // bev1 wraps coffee (pointer copy)

    BeverageBuilder builder2(tea);
    builder2.addExtra("Lemon");
    Beverage* bev2 = builder2.build();

    // Decorator adds Milk to Coffee
    // Note: We wrap bev1. 
    // IMPORTANT: Decorator takes ownership in destructor, so we must be careful not to double delete if shared.
    // In this simple code, we pass new or existing pointers. 
    // BeverageDecorator deletes its member 'beverage'. 
    // 'bev1' points to 'coffee'. 'milkCoffee' will own 'coffee'.
    Beverage* milkCoffee = new MilkDecorator(bev1);

    // Notify customers about new beverages
    cafe.notify(milkCoffee->getName());
    cafe.notify(bev2->getName());

    Logger::getInstance()->log("Cafe system ended");

    // Clean up
    delete milkCoffee;  // This deletes 'bev1' (coffee) because of Decorator destructor
    delete bev2;        // This deletes 'tea'

    return 0;
}
