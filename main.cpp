#include <iostream>
#include <fstream>
#include <sstream>
#include <windows.h>

using namespace std;

class Bill {
public:
    string item;
    int rate;
    int quantity;
};

void addItem() {
    while (true) {
        system("cls");
        int choice;
        cout << "1. Add Item\n2. Back\nChoice: ";
        cin >> choice;

        if (choice == 2) break;

        Bill b;
        cin.ignore();

        cout << "Item Name: ";
        getline(cin, b.item);

        cout << "Rate: ";
        cin >> b.rate;

        cout << "Quantity: ";
        cin >> b.quantity;

        ofstream out("Bill.txt", ios::app);
        out << b.item << "," << b.rate << "," << b.quantity << endl;
        out.close();

        cout << "\nItem Added!\n";
        Sleep(1500);
    }
}

void printBill() {
    int total = 0;

    while (true) {
        system("cls");
        int choice;
        cout << "1. Buy Item\n2. Finish\nChoice: ";
        cin >> choice;

        if (choice == 2) break;

        cin.ignore();
        string buyItem;
        int buyQty;

        cout << "Item Name: ";
        getline(cin, buyItem);

        cout << "Quantity: ";
        cin >> buyQty;

        ifstream in("Bill.txt");
        ofstream out("Temp.txt");

        bool found = false;
        string line;

        while (getline(in, line)) {
            string name;
            int rate, qty;
            char comma;

            stringstream ss(line);
            getline(ss, name, ',');
            ss >> rate >> comma >> qty;

            if (name == buyItem) {
                found = true;

                if (buyQty <= qty) {
                    int amount = buyQty * rate;
                    total += amount;
                    qty -= buyQty;

                    cout << "\nItem  Rate  Qty  Amount\n";
                    cout << name << "  " << rate << "  " << buyQty
                         << "  " << amount << endl;
                } else {
                    cout << "\nNot enough stock!\n";
                }
            }

            out << name << "," << rate << "," << qty << endl;
        }

        in.close();
        out.close();

        remove("Bill.txt");
        rename("Temp.txt", "Bill.txt");

        if (!found) {
            cout << "\nItem not found!\n";
        }

        Sleep(2500);
    }

    system("cls");
    cout << "\nTotal Bill: " << total << endl;
    cout << "Thank you for shopping!\n";
    Sleep(3000);
}

int main() {
    while (true) {
        system("cls");
        int choice;
        cout << "1. Add Item\n2. Print Bill\n3. Exit\nChoice: ";
        cin >> choice;

        if (choice == 1) addItem();
        else if (choice == 2) printBill();
        else break;
    }
    return 0;
}
