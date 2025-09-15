#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Chip {
private:
string name;
int pins;
double voltage;

public:

Chip() : name("Unknown"), pins(0), voltage(0.0) {}


Chip(string n, int p, double v) {
setData(n, p, v);
}


Chip(const Chip& c) {
name = c.name;
pins = c.pins;
voltage = c.voltage;
cout << "Copied chip: " << name << "\n";
}


Chip& operator=(const Chip& c) {
if (this != &c) {
name = c.name;
pins = c.pins;
voltage = c.voltage;
}
return *this;
}


~Chip() {
cout << "Deleted chip: " << name << "\n";
}


void setData(string n, int p, double v) {
if (p <= 0 || v <= 0) {
cerr << "Invalid chip data\n";
name = "Unknown";
pins = 0;
voltage = 0.0;
} else {
name = n;
pins = p;
voltage = v;
}
}


string getName() const { return name; }
int getPins() const { return pins; }
double getVoltage() const { return voltage; }


void print() const {
cout << "Chip: " << name
<< " | Pins: " << pins
<< " | Voltage: " << voltage << " V\n";
}


bool hasVoltage(double v) const { return voltage >= v; }
bool hasPins(int p) const { return pins >= p; }
};

int main() {

Chip c1;
Chip c2("ATmega328P", 28, 5.0);
Chip c3("LM358", 8, 3.3);

c1.setData("NE555", 8, 5.0);

vector<Chip> chips = {c1, c2, c3};

cout << "\n=== All chips ===\n";
for (const auto& c : chips) c.print();

cout << "\n=== Chips with voltage >= 5V ===\n";
for (const auto& c : chips) {
if (c.hasVoltage(5.0)) c.print();
}

cout << "\n=== Chips with pins >= 8 ===\n";
for (const auto& c : chips) {
if (c.hasPins(8)) c.print();
}

return 0;
}
