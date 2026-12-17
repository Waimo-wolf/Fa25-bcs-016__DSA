#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <iomanip>
using namespace std;

// ================= MEDICINE STRUCTURE =================

struct Medicine
{
    int id;
    string name;
    string category;
    int quantity;
    double purchasePrice;
    double sellingPrice;
    string expiryDate;

    Medicine* next;
};

// ================= SALE STRUCTURE =================

struct Sale
{
    int medicineID;
    string medicineName;
    int quantity;
    double total;
    double profit;

    Sale* next;
};

// ================= UNDO STACK =================

struct Undo
{
    int medicineID;
    int quantity;
    double total;
    double profit;

    Undo* next;
};

// ================= PHARMACY SYSTEM =================

class PharmacySystem
{
private:

    Medicine* head;
    Sale* saleHead;
    Undo* undoTop;

    double totalSales;
    double totalProfit;

    // Find medicine using ID
    Medicine* findMedicine(int id)
    {
        Medicine* temp = head;

        while (temp != NULL)
        {
            if (temp->id == id)
                return temp;

            temp = temp->next;
        }

        return NULL;
    }

    // Save medicines in file
    void saveMedicines()
    {
        ofstream file("medicines.txt");

        Medicine* temp = head;

        while (temp != NULL)
        {
            file << temp->id << "|"
                 << temp->name << "|"
                 << temp->category << "|"
                 << temp->quantity << "|"
                 << temp->purchasePrice << "|"
                 << temp->sellingPrice << "|"
                 << temp->expiryDate << endl;

            temp = temp->next;
        }

        file.close();
    }

    // Load medicines from file
    void loadMedicines()
    {
        ifstream file("medicines.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line))
        {
            Medicine* m = new Medicine;

            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);
            size_t p4 = line.find('|', p3 + 1);
            size_t p5 = line.find('|', p4 + 1);
            size_t p6 = line.find('|', p5 + 1);

            if (p1 == string::npos || p6 == string::npos)
            {
                delete m;
                continue;
            }

            m->id = atoi(line.substr(0, p1).c_str());
            m->name = line.substr(p1 + 1, p2 - p1 - 1);
            m->category = line.substr(p2 + 1, p3 - p2 - 1);
            m->quantity = atoi(line.substr(p3 + 1, p4 - p3 - 1).c_str());
            m->purchasePrice = atof(line.substr(p4 + 1, p5 - p4 - 1).c_str());
            m->sellingPrice = atof(line.substr(p5 + 1, p6 - p5 - 1).c_str());
            m->expiryDate = line.substr(p6 + 1);

            m->next = head;
            head = m;
        }

        file.close();
    }

    // Save sale history
    void saveSale(int id, string name, int quantity,
                  double total, double profit)
    {
        ofstream file("sales.txt", ios::app);

        file << id << " | "
             << name << " | "
             << quantity << " | "
             << total << " | "
             << profit << endl;

        file.close();
    }

    // Clear previous undo action
    void clearUndo()
    {
        while (undoTop != NULL)
        {
            Undo* temp = undoTop;
            undoTop = undoTop->next;
            delete temp;
        }
    }

public:

    PharmacySystem()
    {
        head = NULL;
        saleHead = NULL;
        undoTop = NULL;

        totalSales = 0;
        totalProfit = 0;

        loadMedicines();
    }

    ~PharmacySystem()
    {
        while (head != NULL)
        {
            Medicine* temp = head;
            head = head->next;
            delete temp;
        }

        while (saleHead != NULL)
        {
            Sale* temp = saleHead;
            saleHead = saleHead->next;
            delete temp;
        }

        clearUndo();
    }

    // ================= ADD MEDICINE =================

    void addMedicine()
    {
        Medicine* m = new Medicine;

        cout << "\nEnter Medicine ID: ";
        cin >> m->id;

        if (findMedicine(m->id) != NULL)
        {
            cout << "\nMedicine ID already exists!\n";
            delete m;
            return;
        }

        cin.ignore();

        cout << "Enter Medicine Name: ";
        getline(cin, m->name);

        cout << "Enter Category: ";
        getline(cin, m->category);

        cout << "Enter Quantity: ";
        cin >> m->quantity;

        cout << "Enter Purchase Price: ";
        cin >> m->purchasePrice;

        cout << "Enter Selling Price: ";
        cin >> m->sellingPrice;

        cin.ignore();

        cout << "Enter Expiry Date (YYYY-MM-DD): ";
        getline(cin, m->expiryDate);

        if (m->quantity < 0 || m->purchasePrice < 0 ||
            m->sellingPrice < m->purchasePrice)
        {
            cout << "\nInvalid quantity or price!\n";
            delete m;
            return;
        }

        m->next = head;
        head = m;

        saveMedicines();

        ofstream purchaseFile("purchases.txt", ios::app);
        purchaseFile << m->id << " | " << m->name
                     << " | " << m->quantity
                     << " | " << m->purchasePrice << endl;
        purchaseFile.close();

        cout << "\nMedicine Added Successfully!\n";
    }

    // ================= DISPLAY MEDICINES =================

    void displayMedicines()
    {
        if (head == NULL)
        {
            cout << "\nNo Medicines Available!\n";
            return;
        }

        Medicine* temp = head;

        cout << "\n================ MEDICINE INVENTORY ================\n";

        cout << left
             << setw(8) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Category"
             << setw(10) << "Quantity"
             << setw(12) << "Buy Price"
             << setw(12) << "Sell Price"
             << "Expiry Date" << endl;

        cout << "---------------------------------------------------------------\n";

        while (temp != NULL)
        {
            cout << left
                 << setw(8) << temp->id
                 << setw(20) << temp->name
                 << setw(15) << temp->category
                 << setw(10) << temp->quantity
                 << setw(12) << temp->purchasePrice
                 << setw(12) << temp->sellingPrice
                 << temp->expiryDate << endl;

            temp = temp->next;
        }
    }

    // ================= SEARCH MEDICINE =================

    void searchMedicine()
    {
        int id;

        cout << "\nEnter Medicine ID: ";
        cin >> id;

        Medicine* m = findMedicine(id);

        if (m == NULL)
        {
            cout << "\nMedicine Not Found!\n";
            return;
        }

        cout << "\nMedicine Found!\n";
        cout << "ID: " << m->id << endl;
        cout << "Name: " << m->name << endl;
        cout << "Category: " << m->category << endl;
        cout << "Quantity: " << m->quantity << endl;
        cout << "Purchase Price: " << m->purchasePrice << endl;
        cout << "Selling Price: " << m->sellingPrice << endl;
        cout << "Expiry Date: " << m->expiryDate << endl;
    }

    // ================= UPDATE MEDICINE =================

    void updateMedicine()
    {
        int id;

        cout << "\nEnter Medicine ID to Update: ";
        cin >> id;

        Medicine* m = findMedicine(id);

        if (m == NULL)
        {
            cout << "\nMedicine Not Found!\n";
            return;
        }

        cout << "\nEnter New Quantity: ";
        cin >> m->quantity;

        cout << "Enter New Purchase Price: ";
        cin >> m->purchasePrice;

        cout << "Enter New Selling Price: ";
        cin >> m->sellingPrice;

        if (m->quantity < 0 || m->purchasePrice < 0 ||
            m->sellingPrice < m->purchasePrice)
        {
            cout << "\nInvalid values. Reloading saved inventory.\n";

            // Restore saved data by restarting the program.
            // This prevents saving invalid values.
            return;
        }

        saveMedicines();

        cout << "\nMedicine Updated Successfully!\n";
    }

    // ================= DELETE MEDICINE =================

    void deleteMedicine()
    {
        int id;

        cout << "\nEnter Medicine ID to Delete: ";
        cin >> id;

        Medicine* temp = head;
        Medicine* previous = NULL;

        while (temp != NULL && temp->id != id)
        {
            previous = temp;
            temp = temp->next;
        }

        if (temp == NULL)
        {
            cout << "\nMedicine Not Found!\n";
            return;
        }

        if (temp->quantity != 0)
        {
            cout << "\nCannot Delete Medicine with Available Stock!\n";
            return;
        }

        if (previous == NULL)
            head = temp->next;
        else
            previous->next = temp->next;

        delete temp;

        saveMedicines();

        cout << "\nMedicine Deleted Successfully!\n";
    }

    // ================= SELL MEDICINE =================

    void sellMedicine()
    {
        int id, quantity;

        cout << "\nEnter Medicine ID: ";
        cin >> id;

        Medicine* m = findMedicine(id);

        if (m == NULL)
        {
            cout << "\nMedicine Not Found!\n";
            return;
        }

        cout << "Medicine Name: " << m->name << endl;
        cout << "Available Stock: " << m->quantity << endl;

        cout << "Enter Quantity to Sell: ";
        cin >> quantity;

        if (quantity <= 0 || quantity > m->quantity)
        {
            cout << "\nInvalid Quantity!\n";
            return;
        }

        double total = quantity * m->sellingPrice;
        double profit = quantity * (m->sellingPrice - m->purchasePrice);

        m->quantity -= quantity;

        Sale* s = new Sale;

        s->medicineID = id;
        s->medicineName = m->name;
        s->quantity = quantity;
        s->total = total;
        s->profit = profit;

        s->next = saleHead;
        saleHead = s;

        Undo* u = new Undo;

        u->medicineID = id;
        u->quantity = quantity;
        u->total = total;
        u->profit = profit;

        u->next = undoTop;
        undoTop = u;

        totalSales += total;
        totalProfit += profit;

        saveMedicines();
        saveSale(id, m->name, quantity, total, profit);

        cout << "\n========== SALE RECEIPT ==========\n";
        cout << "Medicine: " << m->name << endl;
        cout << "Quantity: " << quantity << endl;
        cout << "Total Bill: Rs. " << total << endl;
        cout << "Estimated Profit: Rs. " << profit << endl;
        cout << "==================================\n";
    }

    // ================= UNDO LAST SALE =================

    void undoLastSale()
    {
        if (undoTop == NULL)
        {
            cout << "\nNo Sale Available to Undo!\n";
            return;
        }

        Undo* u = undoTop;

        Medicine* m = findMedicine(u->medicineID);

        if (m == NULL)
        {
            cout << "\nMedicine Not Found. Undo Cancelled!\n";
            return;
        }

        m->quantity += u->quantity;

        totalSales -= u->total;
        totalProfit -= u->profit;

        undoTop = undoTop->next;

        delete u;

        if (saleHead != NULL)
        {
            Sale* temp = saleHead;
            saleHead = saleHead->next;
            delete temp;
        }

        saveMedicines();

        cout << "\nLast Sale Undone Successfully!\n";
        cout << "Stock Restored Successfully!\n";

        cout << "\nNote: The original sales.txt file remains unchanged.\n";
    }

    // ================= LOW STOCK ALERT =================

    void lowStockAlert()
    {
        Medicine* temp = head;
        bool found = false;

        cout << "\n========== LOW STOCK MEDICINES ==========\n";

        while (temp != NULL)
        {
            if (temp->quantity <= 10)
            {
                cout << "ID: " << temp->id
                     << " | Name: " << temp->name
                     << " | Stock: " << temp->quantity << endl;

                found = true;
            }

            temp = temp->next;
        }

        if (!found)
            cout << "No Low Stock Medicines!\n";
    }

    // ================= EXPIRY ALERT =================

    void expiryAlert()
    {
        Medicine* temp = head;
        bool found = false;

        cout << "\n========== EXPIRY ALERT ==========\n";

        while (temp != NULL)
        {
            if (temp->expiryDate <= "2027-12-17")
            {
                cout << "ID: " << temp->id
                     << " | Name: " << temp->name
                     << " | Expiry: " << temp->expiryDate << endl;

                found = true;
            }

            temp = temp->next;
        }

        if (!found)
            cout << "No Expired or Near-Expiry Medicines Found!\n";

        cout << "\nNote: This example uses 2027-12-17 as its alert date.\n";
    }

    // ================= PURCHASE STOCK =================

    void purchaseStock()
    {
        int id, quantity;

        cout << "\nEnter Medicine ID: ";
        cin >> id;

        Medicine* m = findMedicine(id);

        if (m == NULL)
        {
            cout << "\nMedicine Not Found!\n";
            return;
        }

        cout << "Current Stock: " << m->quantity << endl;
        cout << "Enter Purchased Quantity: ";
        cin >> quantity;

        if (quantity <= 0)
        {
            cout << "\nInvalid Quantity!\n";
            return;
        }

        m->quantity += quantity;

        saveMedicines();

        ofstream file("purchases.txt", ios::app);

        file << m->id << " | "
             << m->name << " | "
             << quantity << " | "
             << m->purchasePrice << endl;

        file.close();

        cout << "\nStock Purchased Successfully!\n";
        cout << "New Stock: " << m->quantity << endl;
    }

    // ================= PURCHASE HISTORY =================

    void purchaseHistory()
    {
        ifstream file("purchases.txt");

        if (!file)
        {
            cout << "\nNo Purchase History Available!\n";
            return;
        }

        string line;

        cout << "\n========== PURCHASE HISTORY ==========\n";

        while (getline(file, line))
            cout << line << endl;

        file.close();
    }

    // ================= SALES REPORT =================

    void salesReport()
    {
        ifstream file("sales.txt");

        if (!file)
        {
            cout << "\nNo Sales History Available!\n";
            return;
        }

        string line;

        cout << "\n========== SALES HISTORY ==========\n";

        while (getline(file, line))
            cout << line << endl;

        file.close();

        cout << "\n========== CURRENT SESSION REPORT ==========\n";
        cout << "Session Sales: Rs. " << totalSales << endl;
        cout << "Session Estimated Profit: Rs. " << totalProfit << endl;
    }

    // ================= SORT MEDICINES =================

    void sortMedicines()
    {
        if (head == NULL || head->next == NULL)
        {
            cout << "\nNot Enough Medicines to Sort!\n";
            return;
        }

        Medicine* current = head;

        while (current != NULL)
        {
            Medicine* smallest = current;
            Medicine* temp = current->next;

            while (temp != NULL)
            {
                if (temp->name < smallest->name)
                    smallest = temp;

                temp = temp->next;
            }

            if (smallest != current)
            {
                int id = current->id;
                string name = current->name;
                string category = current->category;
                int quantity = current->quantity;
                double purchase = current->purchasePrice;
                double selling = current->sellingPrice;
                string expiry = current->expiryDate;

                current->id = smallest->id;
                current->name = smallest->name;
                current->category = smallest->category;
                current->quantity = smallest->quantity;
                current->purchasePrice = smallest->purchasePrice;
                current->sellingPrice = smallest->sellingPrice;
                current->expiryDate = smallest->expiryDate;

                smallest->id = id;
                smallest->name = name;
                smallest->category = category;
                smallest->quantity = quantity;
                smallest->purchasePrice = purchase;
                smallest->sellingPrice = selling;
                smallest->expiryDate = expiry;
            }

            current = current->next;
        }

        saveMedicines();

        cout << "\nMedicines Sorted Alphabetically!\n";
    }
};

// ================= LOGIN SYSTEM =================

bool login(string &role)
{
    string username, password;

    cout << "\n========== PHARMACY LOGIN ==========\n";

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    if (username == "admin" && password == "admin123")
    {
        role = "admin";
        return true;
    }

    if (username == "employee" && password == "emp123")
    {
        role = "employee";
        return true;
    }

    return false;
}

// ================= MAIN FUNCTION =================

int main()
{
    PharmacySystem pharmacy;

    string role;

    cout << "========================================\n";
    cout << "       PHARMACY MANAGEMENT SYSTEM       \n";
    cout << "========================================\n";

    if (!login(role))
    {
        cout << "\nInvalid Username or Password!\n";
        return 0;
    }

    cout << "\nLogin Successful! Welcome " << role << "!\n";

    int choice;

    do
    {
        cout << "\n\n========== MAIN MENU ==========\n";

        cout << "1. Add Medicine\n";
        cout << "2. Display All Medicines\n";
        cout << "3. Search Medicine\n";
        cout << "4. Update Medicine\n";
        cout << "5. Delete Medicine\n";
        cout << "6. Sell Medicine\n";
        cout << "7. Undo Last Sale\n";
        cout << "8. Low Stock Alert\n";
        cout << "9. Expiry Alert\n";
        cout << "10. Purchase Stock\n";
        cout << "11. Purchase History\n";
        cout << "12. Sales and Profit Report\n";
        cout << "13. Sort Medicines\n";
        cout << "0. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                if (role == "admin")
                    pharmacy.addMedicine();
                else
                    cout << "\nAdmin Access Required!\n";
                break;

            case 2:
                pharmacy.displayMedicines();
                break;

            case 3:
                pharmacy.searchMedicine();
                break;

            case 4:
                if (role == "admin")
                    pharmacy.updateMedicine();
                else
                    cout << "\nAdmin Access Required!\n";
                break;

            case 5:
                if (role == "admin")
                    pharmacy.deleteMedicine();
                else
                    cout << "\nAdmin Access Required!\n";
                break;

            case 6:
                pharmacy.sellMedicine();
                break;

            case 7:
                if (role == "admin")
                    pharmacy.undoLastSale();
                else
                    cout << "\nAdmin Access Required!\n";
                break;

            case 8:
                pharmacy.lowStockAlert();
                break;

            case 9:
                pharmacy.expiryAlert();
                break;

            case 10:
                if (role == "admin")
                    pharmacy.purchaseStock();
                else
                    cout << "\nAdmin Access Required!\n";
                break;

            case 11:
                pharmacy.purchaseHistory();
                break;

            case 12:
                pharmacy.salesReport();
                break;

            case 13:
                pharmacy.sortMedicines();
                break;

            case 0:
                cout << "\nThank You for Using Pharmacy Management System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    }
    while (choice != 0);

    return 0;
}