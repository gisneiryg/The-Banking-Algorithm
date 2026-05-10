#include <iostream>
#include <string>
#include <vector>

using namespace std;

/* =====================================================
   CLASS: Client
   Stores information for one bank client
===================================================== */
class Client{

 private:

   /* =====================================================
      CLIENT DATA
   ===================================================== */

   string name;
   int accountNumber;
   double balance;

 public:

   /* =====================================================
      CONSTRUCTOR
      Creates a client with name, account number,
      and balance
   ===================================================== */
   Client(string n, int a, double b){

     name = n;
     accountNumber = a;
     balance = b;
   }

   /* =====================================================
      GETTERS
      Return client information
   ===================================================== */

   // Returns client name
   string getName() const {

     return name;
   }

   // Returns account number
   int getAccNum() const {

     return accountNumber;
   }

   // Returns current balance
   double getBalance () const {

     return balance;
   }

   /* =====================================================
      SETTERS
      Modify client information
   ===================================================== */

   // Updates client name
   void setName (string n) {

     name = n;
   }

   // Updates account number
   void setAccNum (int n) {

     accountNumber = n;
   }

   // Updates balance
   void setBalance (double b){

     balance = b;
   }

   /* =====================================================
      DISPLAY FUNCTION
      Prints client information on screen
   ===================================================== */

   void Display() const {

     cout << "Name: " <<  name << ", "
          << "Account Number: " << accountNumber << ", "
          << "Balance: " << balance << "." <<endl;

   }

};