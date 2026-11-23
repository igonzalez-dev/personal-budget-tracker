
#include <iostream>
#include <string>
#include <iomanip>
#include "Expense.h"

using namespace std;

// Main Program
// Tests the Expense class by allowing the user
// to enter and display one expense.

int main(){

    // Create one object from the Expense class.
    Expense expense;

    // Variables used to receive information from the user.
    string description;
    string category;
    string date;
    double amount;

    // Ask the user to enter the expense information.
    cout << "Enter expense description: ";
    getline(cin, description);

    cout << "Enter category: ";
    getline(cin, category);

    cout << "Enter date (YYYY-MM-DD): ";
    getline(cin, date);

    cout << "Enter amount: ";
    cin >> amount;

    // Check that the amount is a valid positive number.
    if (cin.fail() || amount <= 0){
        cout << "Invalid amount." << endl;
        return 1;
    }

    // Use setters to store the information in the object.
    expense.setDescription(description);
    expense.setCategory(category);
    expense.setDate(date);
    expense.setAmount(amount);

    // Display the information using the getters.
    cout << "\nExpense Information" << endl;
    cout << "-------------------" << endl;

    cout << "Description: " << expense.getDescription() << endl;
    cout << "Category: " << expense.getCategory() << endl;
    cout << "Date: " << expense.getDate() << endl;

    // Display the amount with two decimal places.
    cout << fixed << setprecision(2);
    cout << "Amount: $" << expense.getAmount() << endl;

    return 0;
}
