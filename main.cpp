#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <chrono>
#include "Bank.h"

using namespace std;
using namespace std::chrono;

/* =====================================================
   FUNCTION: trim()
   Removes spaces at the beginning and end of a string
===================================================== */
string trim(const string& s) {

    size_t start = s.find_first_not_of(" \t\n\r");
    size_t end = s.find_last_not_of(" \t\n\r");

    if (start == string::npos || end == string::npos)
        return "";

    return s.substr(start, end - start + 1);
}

/* =====================================================
   FUNCTION: loadClientsFromCSV()
   Reads all clients from a CSV file and stores them
   inside the bank system
===================================================== */
void loadClientsFromCSV(Bank& b, const string& filename) {

    ifstream file(filename);

    // Verify if the file exists
    if (!file.is_open()) {
        cout << filename << "file was not found." << endl;
        return;
    }

    string line;

    // Skip CSV header
    getline(file, line);

    /* =====================================================
       CSV READING LOOP
       Reads every line and extracts client information
    ===================================================== */
    while (getline(file, line)) {

        stringstream ss(line);

        string firstName, lastName, accountStr, balanceStr;

        // Separate data using commas
        if (!getline(ss, firstName, ',')) continue;
        if (!getline(ss, lastName, ',')) continue;
        if (!getline(ss, accountStr, ',')) continue;
        if (!getline(ss, balanceStr, ',')) continue;

        // Remove unnecessary spaces
        string name = trim(firstName + " " + lastName);

        accountStr = trim(accountStr);
        balanceStr = trim(balanceStr);

        try {

            /* =====================================================
               DATA CONVERSION
               Convert text values into numbers
            ===================================================== */
            int accountNumber = stoi(accountStr);
            double balance = stod(balanceStr);

            // Add client into the bank database
            b.addAccount(name, accountNumber, balance);

        } catch (const std::invalid_argument&) {

            // Ignore invalid CSV lines
            cout << "Error en línea CSV: " << line << endl;
            continue;
        }
    }

    file.close();

    cout << "Clients uploaded from CSV" << endl;
}

/* =====================================================
   MAIN PROGRAM
===================================================== */
int main() {

    // Create bank object
    Bank b;

    // Load clients from CSV f8
  
    loadClientsFromCSV(b, "clients.csv");
    //b.generateClients(10000);
    int choice;

    cout << "=== The Banking Algorithm ===" << endl;

    /* =====================================================
       MAIN MENU LOOP
       Keeps the program running until user exits
    ===================================================== */
    do {

        cout << "----Menu----" << endl;
        cout << "1) Add a Client" << endl;
        cout << "2) Remove a Client" << endl;
        cout << "3) Make a Deposit." << endl;
        cout << "4) Make a Withdraw." << endl;
        cout << "5) Show Balance of an account." << endl;
        cout << "6) Show Account Info." << endl;
        cout << "7) Make a Money Transfer Between Accounts." << endl;
        cout << "8) All sorting algorithms" << endl;
        cout << "9) All searching algorithms" << endl;
        cout << "10) All tree building time" << endl;
        cout << "11) Exit" << endl;

        cout << "Choose option: ";
        cin >> choice;

        // Prevent invalid inputs
        if (cin.fail()) {

            cout << "Invalid input. Please enter a number." << endl;

            cin.clear();
            cin.ignore(1000, '\n');

            continue;
        }

        switch(choice) {

            /* =====================================================
               CASE 1 - ADD CLIENT
            ===================================================== */
            case 1: {

                    cout << endl;

                    string clientName;
                    int clientAccount;
                    double clientBalance;

                    cin.ignore();

                    cout << "Enter full name: ";
                    getline(cin, clientName);

                    // Validate account number
                    while (true) {

                        cout << "Enter account number: ";
                        cin >> clientAccount;

                        if (cin.fail()) {

                            cout << "Invalid input. Please enter numbers only.\n";

                            cin.clear();
                            cin.ignore(1000, '\n');
                        }

                        else {

                            break;
                        }
                    }

                    // Validate balance
                    while (true) {

                        cout << "Enter balance: ";
                        cin >> clientBalance;

                        if (cin.fail()) {

                            cout << "Invalid input. Please enter a valid balance.\n";

                            cin.clear();
                            cin.ignore(1000, '\n');
                        }

                        else {

                            break;
                        }
                    }

                    b.addAccount(clientName, clientAccount, clientBalance);

                    cout << endl;
                    cout << "Client Added Successfully!!" << endl;
                    cout << endl;

                    break;
                }
            
            /* =====================================================
               CASE 2 - REMOVE CLIENT
            ===================================================== */
            case 2: {

                cout << endl;

                int clientAccount;

                // Validate account number input
                while (true) {

                    cout << "Enter the account number: ";
                    cin >> clientAccount;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter numbers only.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                if (b.removeAcc(clientAccount)) {

                    cout << endl;
                    cout << "Client removed successfully!" << endl;
                }

                else {

                    cout << endl;
                    cout << "Client not found." << endl;
                }

                cout << endl;

                break;
            }

            /* =====================================================
               CASE 3 - DEPOSIT MONEY
            ===================================================== */
            case 3: {

                int a;
                double amount;

                cout << endl;

                // Validate account number
                while (true) {

                    cout << "Enter the account number to deposit: ";
                    cin >> a;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter numbers only.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                cout << endl;

                // Validate amount
                while (true) {

                    cout << "Enter amount: ";
                    cin >> amount;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter a valid amount.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                cout << endl;

                b.deposit(amount, a);

                cout << endl;

                break;
            }

            /* =====================================================
               CASE 4 - WITHDRAW MONEY
            ===================================================== */
            case 4: {

                int a;
                double amount;

                cout << endl;

                // Validate account number
                while (true) {

                    cout << "Enter the account number to withdraw: ";
                    cin >> a;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter numbers only.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                cout << endl;

                // Validate amount
                while (true) {

                    cout << "Enter amount: ";
                    cin >> amount;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter a valid amount.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                cout << endl;

                b.withdraw(amount, a);

                cout << endl;

                break;
            }

            /* =====================================================
               CASE 5 - SHOW BALANCE
            ===================================================== */
            case 5: {

                int accNum;

                cout << endl;

                // Validate account number
                while (true) {

                    cout << "Enter account number: ";
                    cin >> accNum;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter numbers only.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                cout << endl;

                cout << "Balance: $" << b.getBalance(accNum) << endl;

                cout << endl;

                break;
            }

            /* =====================================================
               CASE 6 - SHOW ACCOUNT INFORMATION
            ===================================================== */
            case 6: {

                int a;

                cout << endl;

                // Validate account number
                while (true) {

                    cout << "Enter the account number: ";
                    cin >> a;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter numbers only.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                cout << endl;

                b.print(a);

                cout << endl;

                break;
            }

            /* =====================================================
               CASE 7 - MONEY TRANSFER
            ===================================================== */
            case 7: {

                int fromAcc, toAcc;
                double amount;

                cout << endl;

                // Validate sender account
                while (true) {

                    cout << "Enter the account number to take money from: ";
                    cin >> fromAcc;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter numbers only.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                cout << endl;

                // Validate receiver account
                while (true) {

                    cout << "Enter the account number to send money to: ";
                    cin >> toAcc;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter numbers only.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                cout << endl;

                // Validate transfer amount
                while (true) {

                    cout << "Enter amount: ";
                    cin >> amount;

                    if (cin.fail()) {

                        cout << "Invalid input. Please enter a valid amount.\n";

                        cin.clear();
                        cin.ignore(1000, '\n');
                    }

                    else {

                        break;
                    }
                }

                cout << endl;

                b.transfer(fromAcc, toAcc, amount);

                cout << endl;

                break;
            }

            /* =====================================================
               CASE 8 - SORTING ALGORITHMS PERFORMANCE
            ===================================================== */
            case 8:

                cout << endl;

                /* -----------------------------
                   INSERTION SORT
                ------------------------------ */
                {
                    vector<Client> backup = b.getDataBase();

                    auto start = high_resolution_clock::now();

                    b.insertion_sort();

                    auto stop = high_resolution_clock::now();

                    double duration =
                    ::duration<double, milli>(stop - start).count();

                    cout << "Insertion sorting time: "
                         << duration << " ms" << endl;

                    b.setDataBase(backup);
                }

                /* -----------------------------
                   QUICKSORT
                ------------------------------ */
                {
                    vector<Client> backup = b.getDataBase();

                    auto start = high_resolution_clock::now();

                    b.sortHighToLow();

                    auto stop = high_resolution_clock::now();

                    double duration =
                    ::duration<double, milli>(stop - start).count();

                    cout << "Quicksort sorting time: "
                         << duration << " ms" << endl;

                    b.setDataBase(backup);
                }

                /* -----------------------------
                   HEAP SORT / MAX HEAP
                ------------------------------ */
                {
                    auto start =
                    std::chrono::high_resolution_clock::now();

                    vector<Client> sorted = b.heapSort();

                    auto end =
                    std::chrono::high_resolution_clock::now();

                    std::chrono::duration<double, std::milli>
                    duration = end - start;

                    cout << "Maxheap sorting time: "
                         << duration.count() << " ms" << endl;
                }

                cout << endl;

                break;

            /* =====================================================
               CASE 9 - SEARCHING ALGORITHMS PERFORMANCE
            ===================================================== */
            case 9:

                cout << endl;

                /* -----------------------------
                   BINARY SEARCH TREE SEARCH
                ------------------------------ */
                {
                    auto root = b.buildBST();

                    auto start = high_resolution_clock::now();

                    b.searchBST(root, 11000);

                    auto stop = high_resolution_clock::now();

                    cout << "Worst case BST search time: "
                         << duration<double, milli>(stop - start).count()
                         << " ms" << endl;

                    b.deleteBST(root);
                }

                /* -----------------------------
                   RED BLACK TREE SEARCH
                ------------------------------ */
                {
                    auto tree = b.RBTreeSort();

                    auto start = high_resolution_clock::now();

                    b.searchRBTree(tree, 11000);

                    auto stop = high_resolution_clock::now();

                    cout << "Worst case RB-Tree search time: "
                         << duration<double, milli>(stop - start).count()
                         << " ms" << endl;
                }

                /* -----------------------------
                   AVL TREE SEARCH
                ------------------------------ */
                {
                    auto root = b.buildAVL();

                    auto start = high_resolution_clock::now();

                    b.searchAVL(root, 11000);

                    auto stop = high_resolution_clock::now();

                    cout << "Worst case AVL search time: "
                         << duration<double, milli>(stop - start).count()
                         << " ms" << endl;

                    b.deleteAVL(root);
                }

                /* -----------------------------
                   LINEAR SEARCH
                ------------------------------ */
                {
                    auto start = high_resolution_clock::now();

                    int result = b.searchAcc(1000009999);

                    auto stop = high_resolution_clock::now();

                    cout << "Linear search result: "
                         << result << endl;

                    cout << "Worst case linear search time: "
                         << duration<double, milli>(stop - start).count()
                         << " ms" << endl;
                }

                cout << endl;

                break;

            /* =====================================================
               CASE 10 - TREE BUILDING PERFORMANCE
            ===================================================== */
            case 10:
                cout << endl;

                /* -----------------------------
                   RED BLACK TREE BUILDING
                ------------------------------ */
                {
                    auto start = high_resolution_clock::now();

                    auto tree = b.RBTreeSort();

                    auto stop = high_resolution_clock::now();

                    double duration =
                    ::duration<double, milli>(stop - start).count();

                    cout << "RB Tree Building time: "
                         << duration << " ms" << endl;
                }

                /* -----------------------------
                   AVL TREE BUILDING
                ------------------------------ */
                {
                    auto start = high_resolution_clock::now();

                    Bank::AVLNode* avlRoot = b.buildAVL();

                    auto stop = high_resolution_clock::now();

                    double duration =
                    std::chrono::duration<double, std::milli>
                    (stop - start).count();

                    cout << "AVL Building time: "
                         << duration << " ms" << endl;

                    b.deleteAVL(avlRoot);
                }
                cout << endl;
                break;

            /* =====================================================
               CASE 11 - EXIT PROGRAM
            ===================================================== */
            case 11:
                
                cout << endl;

                cout << "Thank you for using our banking system. Goodbye!" << endl;

                break;

            /* =====================================================
               DEFAULT CASE - INVALID OPTION
            ===================================================== */
            default:

                cout << "Invalid choice, please try again." << endl;
        }

    } while(choice != 11);

    return 0;
}