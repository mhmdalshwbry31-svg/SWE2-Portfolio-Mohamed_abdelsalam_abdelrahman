#include "cafe_patterns.h"

// Logger Implementation
Logger* Logger::instance = nullptr;

Logger* Logger::getInstance() {
    if (!instance) instance = new Logger();
    return instance;
}

void Logger::log(const string& msg) {
    cout << "[LOG]: " << msg << endl;
}

// BeverageFactory Implementation
Beverage* BeverageFactory::createBeverage(const string& type) {
    if (type == "coffee") return new Coffee();
    if (type == "tea") return new Tea();
    return nullptr;
}

// BeverageBuilder Implementation
BeverageBuilder::BeverageBuilder(Beverage* b) : beverage(b) {}

BeverageBuilder* BeverageBuilder::addExtra(const string& e) {
    extra = e;
    return this;
}

Beverage* BeverageBuilder::build() {
    string msg;
    if (extra != "") 
        msg = beverage->getName() + " with " + extra + " built";
    else 
        msg = beverage->getName() + " built";
        
    Logger::getInstance()->log(msg);
    return beverage;
}

string BeverageBuilder::getExtra() {
    return extra;
}

// BeverageDecorator Implementation
BeverageDecorator::BeverageDecorator(Beverage* b) : beverage(b) {}
BeverageDecorator::~BeverageDecorator() { 
    // Takes ownership of the beverage it decorates
    delete beverage; 
}

string BeverageDecorator::getName() { return beverage->getName(); }
double BeverageDecorator::cost() { return beverage->cost(); }

// MilkDecorator Implementation
MilkDecorator::MilkDecorator(Beverage* b) : BeverageDecorator(b) {}
string MilkDecorator::getName() { return beverage->getName() + " + Milk"; }
double MilkDecorator::cost() { return beverage->cost() + 1.0; }

// Customer Implementation
Customer::Customer(string n) : name(n) {}
void Customer::update(const string& message) {
    cout << name << " received notification: " << message << endl;
}

// Cafe Implementation
void Cafe::attach(Observer* c) {
    customers.push_back(c);
}
void Cafe::notify(const string& message) {
    for (auto c : customers) c->update(message);
}
