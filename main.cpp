#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

struct Item {
    int code;
    string name;
    int quantity;
    double price;
    double gst;
};

class Cart {
public:
    Item items[100];
    int count;

    Cart() {
        count = 0;
    }

    void addItem(Item item) {
        if (count < 100) {
            items[count++] = item;
            cout << "\nItem added successfully!\n";
        } else {
            cout << "\nCart is full!\n";
        }
    }
};

class BillingCounter {
public:

    // Overloading 1: Calculate single item amount
    double computeAmount(Item item) {
        return item.quantity * item.price;
    }

    // Overloading 2: Calculate complete cart amount
    double computeAmount(Cart cart) {
        double total = 0;

        for (int i = 0; i < cart.count; i++) {
            total += computeAmount(cart.items[i]) *
                     (1 + cart.items[i].gst / 100);
        }

        return total;
    }

    // Overloading 3: Calculate member cart amount
    double computeAmount(Cart cart, double discount) {
        double total = computeAmount(cart);
        double subtotal = 0;

        for (int i = 0; i < cart.count; i++) {
            subtotal += computeAmount(cart.items[i]);
        }

        return total - (subtotal * discount / 100);
    }

    void printBill(Cart cart, string customer,
                   bool member) {

        double subtotal = 0;
        double totalGST = 0;
        double gstSummary[5] = {0, 0, 0, 0, 0};
        double slabs[5] = {0, 5, 12, 18, 28};

        cout << "\n";
        cout << "========================================================\n";
        cout << "              SUPERMARKET BILLING SYSTEM\n";
        cout << "========================================================\n";
        cout << "Customer Name: " << customer << endl;
        cout << "Membership   : " << (member ? "Yes" : "No") << endl;

        cout << "--------------------------------------------------------\n";
        cout << left << setw(8) << "Code"
             << setw(15) << "Item"
             << right << setw(5) << "Qty"
             << setw(9) << "Price"
             << setw(7) << "GST"
             << setw(11) << "Amount" << endl;

        cout << "--------------------------------------------------------\n";

        for (int i = 0; i < cart.count; i++) {
            Item item = cart.items[i];

            double amount = computeAmount(item);
            double tax = amount * item.gst / 100;

            subtotal += amount;
            totalGST += tax;

            for (int j = 0; j < 5; j++) {
                if (item.gst == slabs[j]) {
                    gstSummary[j] += tax;
                    break;
                }
            }

            cout << left << setw(8) << item.code
                 << setw(15) << item.name
                 << right << setw(5) << item.quantity
                 << setw(9) << fixed << setprecision(2)
                 << item.price
                 << setw(7) << item.gst
                 << setw(11) << amount + tax << endl;
        }

        double discount = member ? subtotal * 0.05 : 0;
        double finalAmount = subtotal + totalGST - discount;

        cout << "--------------------------------------------------------\n";
        cout << fixed << setprecision(2);

        cout << "Subtotal       : Rs. " << subtotal << endl;
        cout << "Total GST      : Rs. " << totalGST << endl;
        cout << "Member Discount: Rs. " << discount << endl;

        cout << "\nGST SLAB-WISE SUMMARY\n";
        cout << "--------------------------------------------------------\n";

        for (int i = 0; i < 5; i++) {
            cout << slabs[i] << "% GST : Rs. "
                 << gstSummary[i] << endl;
        }

        cout << "--------------------------------------------------------\n";
        cout << "FINAL AMOUNT   : Rs. " << finalAmount << endl;
        cout << "========================================================\n";
        cout << "          THANK YOU! VISIT AGAIN!\n";
        cout << "========================================================\n";

        saveBill(cart, customer, member, subtotal,
                 totalGST, discount, finalAmount);
    }

    void saveBill(Cart cart, string customer, bool member,
                  double subtotal, double gst,
                  double discount, double finalAmount) {

        ofstream file("sales_today.txt", ios::app);

        if (!file) {
            cout << "Error opening sales file!\n";
            return;
        }

        file << fixed << setprecision(2);
        file << "\n========================================\n";
        file << "Customer: " << customer << endl;
        file << "Membership: " << (member ? "Yes" : "No") << endl;
        file << "Items purchased:\n";

        for (int i = 0; i < cart.count; i++) {
            file << cart.items[i].name
                 << " | Qty: " << cart.items[i].quantity
                 << " | Price: " << cart.items[i].price
                 << " | GST: " << cart.items[i].gst << "%\n";
        }

        file << "Subtotal: Rs. " << subtotal << endl;
        file << "GST: Rs. " << gst << endl;
        file << "Discount: Rs. " << discount << endl;
        file << "Final Amount: Rs. " << finalAmount << endl;
        file << "========================================\n";

        file.close();

        cout << "\nBill saved to sales_today.txt\n";
    }
};

int main() {
    BillingCounter billing;
    Cart cart;

    string customer;
    int choice;
    bool member;
    Item item;

    cout << "========================================\n";
    cout << "       SUPERMARKET BILLING SYSTEM\n";
    cout << "========================================\n";

    cout << "Enter Customer Name: ";
    getline(cin, customer);

    cout << "Is Customer a Member? (1=Yes, 0=No): ";
    cin >> choice;
    member = (choice == 1);

    do {
        cout << "\n1. Add Item";
        cout << "\n2. Generate Bill";
        cout << "\n3. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "\nEnter Item Code: ";
            cin >> item.code;

            cout << "Enter Item Name: ";
            cin >> ws;
            getline(cin, item.name);

            cout << "Enter Quantity: ";
            cin >> item.quantity;

            cout << "Enter Price: ";
            cin >> item.price;

            cout << "Enter GST Slab (0,5,12,18,28): ";
            cin >> item.gst;

            if (item.quantity <= 0 || item.price < 0 ||
                (item.gst != 0 && item.gst != 5 &&
                 item.gst != 12 && item.gst != 18 &&
                 item.gst != 28)) {
                cout << "Invalid item details!\n";
                break;
            }

            cart.addItem(item);
            break;

        case 2:
            if (cart.count == 0) {
                cout << "Cart is empty!\n";
            } else {
                billing.printBill(cart, customer, member);
            }
            break;

        case 3:
            cout << "\nThank you for using the system!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 3);

    return 0;
}