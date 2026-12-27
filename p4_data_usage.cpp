#include <iostream>
#include <fstream>
using namespace std;

class Data {
private:
    int gb;
    int mb;
    void fix();

public:
    Data(int gb = 0, int mb = 0);
    Data operator+(const Data &d) const;
    bool operator>(const Data &d) const;
    friend ostream& operator<<(ostream &out, const Data &d);
    friend istream& operator>>(istream &in, Data &d);
};

void Data::fix() {
    gb = gb + mb / 1024;
    mb = mb % 1024;
}

Data::Data(int gb, int mb) {
    this->gb = gb;
    this->mb = mb;
    fix();
}

Data Data::operator+(const Data &d) const {
    Data result(gb + d.gb, mb + d.mb);
    return result;
}

bool Data::operator>(const Data &d) const {
    int total1 = gb * 1024 + mb;
    int total2 = d.gb * 1024 + d.mb;
    return total1 > total2;
}

ostream& operator<<(ostream &out, const Data &d) {
    out << d.gb << " GB " << d.mb << " MB";
    return out;
}

istream& operator>>(istream &in, Data &d) {
    in >> d.gb >> d.mb;
    d.fix();
    return in;
}

int main() {
    Data a(1, 500);
    Data b(0, 700);
    Data c(0, 2100);

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = " << c << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a > b : " << (a > b ? "Yes" : "No") << endl;
    cout << "a > c : " << (a > c ? "Yes" : "No") << endl;

    int days;
    cout << "How many days? ";
    cin >> days;

    Data total;
    Data today;
    Data highest;
    int highestDay = 1;

    ofstream file("usage.txt");

    for (int i = 1; i <= days; i++) {
        cout << "Day " << i << " usage (GB MB): ";
        cin >> today;

        total = total + today;

        if (i == 1 || today > highest) {
            highest = today;
            highestDay = i;
        }

        file << "Day " << i << ": " << today << endl;
    }

    file << "Total: " << total << endl;
    file << "Highest: Day " << highestDay << endl;

    file.close();

    cout << "Report saved in usage.txt" << endl;

    return 0;
}
