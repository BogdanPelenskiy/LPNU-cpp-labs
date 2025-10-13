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
        if (n.empty() || p <= 0 || v <= 0) {
            cerr << "❌ Invalid chip data (порожня назва або некоректні значення)\n";
            name = "Unknown";
            pins = 0;
            voltage = 0.0;
        } else {
            name = n;
            pins = p;
            voltage = v;
        }    }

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
    vector<Chip> chips;
    int n;

    cout << "Скільки мікросхем ви хочете ввести? ";
    cin >> n;
    cin.ignore();

    chips.reserve(n);

    for (int i = 0; i < n; ++i) {
        string name;
        int pins;
        double voltage;

        cout << "\nМікросхема №" << i + 1 << ":\n";
        cout << "Назва: ";
        getline(cin, name);
        cout << "Кількість ніжок: ";
        cin >> pins;
        cout << "Робоча напруга (V): ";
        cin >> voltage;
        cin.ignore();

        chips.emplace_back(name, pins, voltage);
    }

    cout << "\n=== Усі мікросхеми ===\n";
    for (const auto& c : chips) c.print();

    cout << "\n=== Мікросхеми з напругою >= 5V ===\n";
    for (const auto& c : chips) {
        if (c.hasVoltage(5.0)) c.print();
    }

    cout << "\n=== Мікросхеми з кількістю ніжок >= 8 ===\n";
    for (const auto& c : chips) {
        if (c.hasPins(8)) c.print();
    }

    return 0;
}
