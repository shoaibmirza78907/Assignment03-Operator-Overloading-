#include <iostream>
using namespace std;

// Answer 1: const ensures that the operator+ function does not modify the calling object.

// Answer 2: operator<< is a friend function because cout is on the left side of <<, not a Weight object.

class Weight {
private:
    int kg;
    int grams;
    void fix();
public:
    Weight(int kg = 0, int grams = 0);
    Weight operator+(const Weight &w) const;
    friend ostream& operator<<(ostream &out, const Weight &w);
};

void Weight::fix() {
    kg = kg + grams / 1000;
    grams = grams % 1000;
}

Weight::Weight(int kg, int grams) {
    this->kg = kg;
    this->grams = grams;
    fix();
}

Weight Weight::operator+(const Weight &w) const {
    Weight result(kg + w.kg, grams + w.grams);
    return result;
}

ostream& operator<<(ostream &out, const Weight &w) {
    out << w.kg << " kg " << w.grams << " g";
    return out;
}

int main() {
    Weight rice(5, 750);
    Weight sugar(2, 400);
    Weight flour(0, 2500);
    cout << "Rice: " << rice << endl;
    cout << "Sugar: " << sugar << endl;
    cout << "Flour: " << flour << endl;
    cout << "Rice + Sugar = " << rice + sugar << endl;
    Weight total = rice + sugar + flour;
    cout << "Total = " << total << endl;
    return 0;
}
