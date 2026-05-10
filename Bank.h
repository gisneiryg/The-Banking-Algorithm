#include <map>
#include <string>
#include <vector>
#include "Client.h"
#include <algorithm>
#include <queue>

//using namespace std;

/* =====================================================
   CLASS: Bank
   Stores and manages all bank accounts and algorithms
===================================================== */
class Bank {

  private:

/* =====================================================
   DATABASE
   Vector that stores all client accounts
===================================================== */
vector <Client> DataBase;

  public:

/* =====================================================
   CONSTRUCTORS
===================================================== */

// Default constructor
// Reserves memory for better performance
Bank () {
   DataBase.reserve(10000);
}

// Constructor using an existing vector of clients
Bank (vector <Client> clients ){
  DataBase = clients;

}

/* =====================================================
   DATABASE FUNCTIONS
===================================================== */

// Returns the full database
// Used for testing and restoring sorting states
vector<Client> getDataBase() {
    return DataBase;
}

// Replaces the current database
// Used after timing algorithms
void setDataBase(const vector<Client>& data) {
    DataBase = data;
}

/* =====================================================
   CLIENT GENERATION
===================================================== */

// Generates random clients automatically
void generateClients(int numClients) {
    for (int i = 1; i <= numClients; i++) {

        string name = "Client_" + to_string(i);
        int accountNumber = 1000000 + i;
        double balance = (rand() % 1000000) / 100.0;

        addAccount(name, accountNumber, balance);
    }

    cout << numClients << "  accounts were generated." << endl;
}

/* =====================================================
   ACCOUNT MANAGEMENT
===================================================== */

// Adds a new client account
void addAccount (string n, int a, double b){

  Client newClient (n,a,b);

  DataBase.push_back (newClient);

}

/* =====================================================
   WITHDRAW FUNCTION
===================================================== */

// Withdraws money if account exists
// Returns true if successful
bool withdraw (const double amount, int accNumber){

  int accNum = searchAcc (accNumber);

  // Verify if account exists
  if (accNum == -1) {
    cout << "The account which is sending the money does not exist" << endl;
    return false;
  }

  // Verify valid amount
  if (amount <= 0){  

    cout << "Invalid amount " << endl;
    return false;

  }

  // Verify sufficient funds
  else if(amount > DataBase[accNum].getBalance()) {

    cout << "Insufficient funds" << endl; 
    return false;

  }

  // Complete withdrawal
  else{

    DataBase[accNum].setBalance(
      DataBase[accNum].getBalance() - amount
    );

    cout << "Withdrawal successful. Your new balance is: $ "
         << DataBase[accNum].getBalance() << endl;

    return true;
  }
}

/* =====================================================
   DEPOSIT FUNCTION
===================================================== */

// Deposits money into an account
void deposit (double amount, int accNumber ){

  int accNum = searchAcc (accNumber);

  // Verify account exists
  if (accNum == -1) {

    cout << "The account which is sending the money does not exist" << endl;
    return;
  }

  // Add money
  DataBase[accNum].setBalance(
    DataBase[accNum].getBalance() + amount
  );

  cout << "Deposit successful. Your new balance is: $"
       << DataBase[accNum].getBalance() << endl;

}

/* =====================================================
   MONEY TRANSFER
===================================================== */

// Transfers money between two accounts
bool transfer (int fromAcc, int toAcc, double amount) {

  int fromIndex = searchAcc (fromAcc);

  // Verify sender account
  if (fromIndex == -1) {

    cout << "The account which is sending the money does not exist" << endl;
    return false;
  }

  int toIndex = searchAcc (toAcc);

  // Verify receiver account
  if (toIndex == -1) {

    cout << "The account which is receiving the money does not exist" << endl;
    return false;
  }

  // Verify balance
  if (DataBase [fromIndex].getBalance() < amount){

    cout << "The sending account does not have enough money, you are poor" << endl;
    return false;

  }

  // Remove money from sender
  DataBase[fromIndex].setBalance(
    DataBase[fromIndex].getBalance() - amount
  );

  // Add money to receiver
  DataBase[toIndex].setBalance(
    DataBase[toIndex].getBalance() + amount
  );

  cout << "Money transfer completed of: $" << amount << endl;

  return true;
}

/* =====================================================
   GET BALANCE
===================================================== */

// Returns the balance of an account
double getBalance(int a){

    int accNum = searchAcc(a);

    if (accNum != -1){

      return DataBase[accNum].getBalance();
    }

    cout << "Account not found!" << endl;

    return -1;
}

/* =====================================================
   LINEAR SEARCH
===================================================== */

// Searches an account by account number
// Returns index if found
int searchAcc (int a) {

    for (int i = 0; i < DataBase.size(); i++) {

      if (DataBase[i].getAccNum() == a) {
        return i;
      }
    }

  return -1;
}

/* =====================================================
   PRINT ONE CLIENT
===================================================== */

// Displays one client using account number
void print (int a) {

    int index = searchAcc (a);

    if (index != -1) {

        DataBase [index].Display();
    }

    else {

      cout << "Client not found" << endl;
    }
}

/* =====================================================
   PRINT ALL CLIENTS
===================================================== */

// Displays all clients
void printAll () const {

    if (DataBase.empty()) {

      cout << "Database is empty" << endl;
    }

    for (int i = 0; i < DataBase.size(); i++){

        DataBase[i].Display();
    }
}

/* =====================================================
   REMOVE ACCOUNT
===================================================== */

// Removes an account using account number
bool removeAcc (int a){

    for (int i = 0; i < DataBase.size(); i++) {

      if (DataBase[i].getAccNum() == a){

        DataBase.erase(DataBase.begin() + i);

        return true;
      }
    }

    return false;
}

/* =====================================================
   INSERTION SORT
===================================================== */

// Sorts clients from low to high balance
void insertion_sort(){

  for (int i = 1; i < DataBase.size(); i++){ 

    // Element being inserted
    Client key = DataBase[i];

    int j = i - 1;

    // Move larger elements
    while (j >= 0 &&
           DataBase[j].getBalance() > key.getBalance()){

      DataBase[j + 1] = DataBase[j];

      j--;
    }

    DataBase[j + 1] = key;
  }
}

/* =====================================================
   RED BLACK TREE USING MAP
===================================================== */

// Stores balances from high to low
std::map<double, std::vector<Client>, std::greater<double>> RBTreeSort() {

    std::map<double,
             std::vector<Client>,
             std::greater<double>> tree;

    for (const auto& c : DataBase) {

        // Allows duplicate balances
        tree[c.getBalance()].push_back(c);
    }

    return tree;
}

/* =====================================================
   QUICK SORT
===================================================== */

// Sorts balances from high to low
void sortHighToLow() {

    if (!DataBase.empty()) {

        quickSort(0, DataBase.size() - 1);
    }
}

/* =====================================================
   QUICK SORT RECURSION
===================================================== */

// Recursive QuickSort function
void quickSort(int low, int high) {

    if (low < high) {

        int pi = partition(low, high);

        quickSort(low, pi - 1);
        quickSort(pi + 1, high);
    }
}

/* =====================================================
   QUICK SORT PARTITION
===================================================== */

// Organizes elements around pivot
int partition(int low, int high) {

    double pivot = DataBase[high].getBalance();

    int i = low - 1;

    for (int j = low; j < high; j++) {

        if (DataBase[j].getBalance() > pivot) {

            i++;

            std::swap(DataBase[i], DataBase[j]);
        }
    }

    std::swap(DataBase[i + 1], DataBase[high]);

    return i + 1;
}

/* =====================================================
   BST NODE
===================================================== */

struct BSTNode {

    Client data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(const Client& c)
        : data(c), left(nullptr), right(nullptr) {}
};

/* =====================================================
   BST INSERT
===================================================== */

// Inserts a node into BST
BSTNode* insertBST(BSTNode* root, const Client& c) {

    if (root == nullptr) {

        return new BSTNode(c);
    }

    if (c.getBalance() < root->data.getBalance()) {

        root->left = insertBST(root->left, c);

    } else {

        root->right = insertBST(root->right, c);
    }

    return root;
}

/* =====================================================
   BUILD BST
===================================================== */

// Builds a BST from database
BSTNode* buildBST() {

    BSTNode* root = nullptr;

    for (const auto& c : DataBase) {

        root = insertBST(root, c);
    }

    return root;
}

/* =====================================================
   BST SEARCH
===================================================== */

// Searches balance inside BST
BSTNode* searchBST(BSTNode* root, double balance) {

    if (root == nullptr ||
        root->data.getBalance() == balance)

        return root;

    if (balance < root->data.getBalance())

        return searchBST(root->left, balance);

    else

        return searchBST(root->right, balance);
}

/* =====================================================
   BST MEMORY CLEANUP
===================================================== */

// Frees BST memory
void deleteBST(BSTNode* root) {

    if (root == nullptr) return;

    deleteBST(root->left);
    deleteBST(root->right);

    delete root;
}

/* =====================================================
   AVL NODE
===================================================== */

struct AVLNode {

    Client data;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(const Client& c)
        : data(c),
          left(nullptr),
          right(nullptr),
          height(1) {}
};

/* =====================================================
   AVL HEIGHT
===================================================== */

// Returns node height
int heightAVL(AVLNode* node) {

    if (node == nullptr) return 0;

    return node->height;
}

/* =====================================================
   AVL BALANCE FACTOR
===================================================== */

// Calculates AVL balance factor
int getBalance(AVLNode* node) {

    if (node == nullptr) return 0;

    return heightAVL(node->left)
         - heightAVL(node->right);
}

/* =====================================================
   AVL UPDATE HEIGHT
===================================================== */

// Updates node height
void updateHeight(AVLNode* node) {

    if (node != nullptr)

        node->height =
        1 + std::max(heightAVL(node->left),
                     heightAVL(node->right));
}

/* =====================================================
   AVL ROTATIONS
===================================================== */

// Right rotation
AVLNode* rotateRight(AVLNode* y) {

    AVLNode* x  = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left  = T2;

    updateHeight(y);
    updateHeight(x);

    return x;
}

// Left rotation
AVLNode* rotateLeft(AVLNode* x) {

    AVLNode* y  = x->right;
    AVLNode* T2 = y->left;

    y->left  = x;
    x->right = T2;

    updateHeight(x);
    updateHeight(y);

    return y;
}

/* =====================================================
   AVL INSERT
===================================================== */

// Inserts a node and rebalances tree
AVLNode* insertAVL(AVLNode* node, const Client& c) {

    // Standard BST insertion
    if (node == nullptr)

        return new AVLNode(c);

    if (c.getBalance() < node->data.getBalance())

        node->left  = insertAVL(node->left,  c);

    else

        node->right = insertAVL(node->right, c);

    // Update height
    updateHeight(node);

    // Get balance factor
    int balance = getBalance(node);

    // Left Left case
    if (balance > 1 &&
        c.getBalance() < node->left->data.getBalance())

        return rotateRight(node);

    // Right Right case
    if (balance < -1 &&
        c.getBalance() >= node->right->data.getBalance())

        return rotateLeft(node);

    // Left Right case
    if (balance > 1 &&
        c.getBalance() >= node->left->data.getBalance()) {

        node->left = rotateLeft(node->left);

        return rotateRight(node);
    }

    // Right Left case
    if (balance < -1 &&
        c.getBalance() < node->right->data.getBalance()) {

        node->right = rotateRight(node->right);

        return rotateLeft(node);
    }

    return node;
}

/* =====================================================
   BUILD AVL TREE
===================================================== */

// Builds an AVL Tree
AVLNode* buildAVL() {

    AVLNode* root = nullptr;

    for (const auto& c : DataBase) {

        root = insertAVL(root, c);
    }

    return root;
}

/* =====================================================
   AVL MEMORY CLEANUP
===================================================== */

// Frees AVL memory
void deleteAVL(AVLNode* root) {

    if (root == nullptr) return;

    deleteAVL(root->left);
    deleteAVL(root->right);

    delete root;
}

/* =====================================================
   HEAP SORT
===================================================== */

// Sorts using Max Heap
vector<Client> heapSort() {

    // Comparator for Max Heap
    auto cmp = [](const Client& a, const Client& b) {

        return a.getBalance() < b.getBalance();
    };

    // Create heap
    std::priority_queue<
        Client,
        std::vector<Client>,
        decltype(cmp)
    > heap(cmp);

    // Insert all clients
    for (const auto& c : DataBase) {

        heap.push(c);
    }

    // Vector with sorted results
    vector<Client> sorted;

    // Extract in order
    while (!heap.empty()) {

        sorted.push_back(heap.top());

        heap.pop();
    }

    return sorted;
}

/* =====================================================
   RED BLACK TREE SEARCH
===================================================== */

// Searches balance inside RB Tree
Client* searchRBTree(
    std::map<double,
    std::vector<Client>,
    std::greater<double>>& tree,
    double balance
) {

    auto it = tree.find(balance);

    if (it == tree.end()) return nullptr;

    // Return first client if duplicates exist
    return &(it->second[0]);
}

/* =====================================================
   AVL SEARCH
===================================================== */

// Searches balance inside AVL tree
AVLNode* searchAVL(AVLNode* root, double balance) {

    if (root == nullptr ||
        root->data.getBalance() == balance)

        return root;

    if (balance < root->data.getBalance())

        return searchAVL(root->left, balance);

    else

        return searchAVL(root->right, balance);
}

};