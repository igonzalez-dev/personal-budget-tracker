
#include <iostream>
#include <string>
#include <iomanip>
#include "Expense.h"

using namespace std;

// Main Program
// Allows the uesr to enter mutliple expenses and display the information stored in the array.

int main(){

    // Create an array that can hold 10 Expense objects.
    const int SIZE = 10;
    Expense expenses[SIZE];

    //Number of expenses the user wants to enter.
    int count;

    cout <<"How many expenses would you like to enter? (1-10): ";
    cin >> count;
    
    //Check if the number of expenses is valid.
    if(cin.fail() || count < 1 || count > SIZE){
        cout << "Invalid number of expenses." << endl;
        return 1;
    }
    //Remove the leftover Enter key from cin.
    cin.ignore(1000, '\n');
    
    // Variables used to receive information from the user.
    string description;
    string category;
    string date;
    double amount;

    //Input Loop
    //Repeats until all requested expenses are entered.
    for(int i = 0; i <count; i++){

        cout << "\nExpense " << i + 1 << endl;

        cout << "Enter description: ";
        getline(cin, description);

        cout << "Enter Category: ";
        getline(cin, category);

        cout << "Enter date (YYYY-MM-DD): ";
        getline(cin, date);

        cout <<"Enter amount: ";
        cin >> amount;

        //Check if the amount is valid.
        if(cin.fail() || amount <= 0){
            cout << "Invalid amount." << endl;
            return 1;
        }

        //Clear the leftover Enter key before the next expense.
        cin.ignore(1000, '\n');

        //Store the information in the current Expense object.
        expenses[i].setDescription(description);
        expenses[i].setCategory(category);
        expenses[i].setDate(date);
        expenses[i].setAmount(amount);
    }

      // Display all expenses.
    cout << "\nExpense List" << endl;
    cout << "------------------------" << endl;

    // Display money using two decimal places.
    cout << fixed << setprecision(2);

    // Display Loop
    // Goes through each expense stored in the array.
    for (int i = 0; i < count; i++){

        cout << "\nExpense " << i + 1 << endl;
        cout << "Description: " << expenses[i].getDescription() << endl;
        cout << "Category: " << expenses[i].getCategory() << endl;
        cout << "Date: " << expenses[i].getDate() << endl;
        cout << "Amount: $" << expenses[i].getAmount() << endl;
    }

    return 0;
}