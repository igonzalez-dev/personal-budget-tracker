
#include <iostream>
#include <string>
#include <iomanip>
#include "Expense.h"

using namespace std;

// Main Program
// Allows the uesr to enter mutliple expenses and display the information stored in the array.
//Function Declarations
void addExpense(Expense expenses[], int &count, int size);
void viewExpenses(Expense expenses[], int count);
void sortExpenses(Expense expenses[], int count);

int main(){

    // Array that stores up to 10 Expense objects.
    const int SIZE = 10;
    Expense expenses[SIZE];

    //Number of expenses stored and menu selection.
    int count = 0;
    int choice = 0;

    //Main Menu
    //Repeats until the user chooses Exit.
    do{
        cout << "\nPERSONAL BUDGET AND EXPENSE TRACKER" << endl;
        cout << "1. Add expense" << endl;
        cout << "2. View expense" << endl;
        cout << "3. Sort Expenses by Amount" << endl;
        cout << "4. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        //Check if the user entered a number.
        if(cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice. Enter a number." << endl;
            choice = 0;
        }
        else{
            cin.ignore(1000, '\n');

            //Choose which function to run.
            switch(choice){
                case 1:
                    addExpense(expenses, count, SIZE);
                    break;

                case 2:
                    viewExpenses(expenses, count);
                    break;
                case 3:
                    sortExpenses(expenses, count);
                    break;
                
                case 4:
                    cout << "Goodbye!" << endl;
                    break;

                default:
                    cout << "Invalid choice. Choose 1, 2, or 3." << endl;

            }
        }

    } while(choice != 4);
    
    return 0;
}

 //Add Expense Function
//Adds one expense to the array.
void addExpense(Expense expenses[], int &count, int size){

    //Check if there is room for another expense.
    if (count >= size){
        cout << "The expense list is full." << endl;
        return;
    }

    //Variables for the expense information.
    string description;
    string category;
    string date;
    double amount;

    cout << "Enter description: ";
    getline(cin, description);

    cout << "Enter category: ";
    getline(cin, category);

    cout << "Enter date (YYYY-MM-DD): ";
    getline(cin, date);

    
    // Amount Input
    // Keep asking until the user enters a positive number.
    do{
        cout << "Enter amount: ";
        cin >> amount;

        // Check if the user entered something other than a number.
        if(cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid amount. Please enter a number." << endl;
            amount = 0;
        }
        else{
            cin.ignore(1000, '\n');

            // Check if the number is positive.
            if(amount <= 0){
                cout << "Amount must be greater than 0." << endl;
            }
        }

    } while(amount <= 0);


    //Store information in the current Expense object.
    expenses[count].setDescription(description);
    expenses[count].setCategory(category);
    expenses[count].setDate(date);
    expenses[count].setAmount(amount);

    //Increase the number of saved expenses.
    count++;

    cout << "Expense added successfully." << endl;
}

//View Expenses Function
//Displays every expense that has been entered.
void viewExpenses(Expense expenses[], int count){

    //Check if the array has any entered expenses.
    if (count == 0){
        cout << "No expenses entered yet." << endl;
        return;
    }

    cout << "\nExpense List" << endl;
    cout << "--------------------" << endl;
    cout << fixed << setprecision(2);

    //Display each expense stored in the array.
    for (int i = 0; i < count; i++){

        cout << "\nExpense " << i + 1 << endl;
        cout << "Description: " << expenses[i].getDescription() << endl;
        cout << "Category: " << expenses[i].getCategory() << endl;
        cout << "Date: " << expenses[i].getDate() << endl;
        cout << "Amount: $" << expenses[i].getAmount() << endl;
    }

}

    //Bubble Sort Function
    //Sorts expenses by amount, from smallest to largest.
    void sortExpenses(Expense expenses[], int count){

        //Check if there are enough expenses to sort.
        if(count < 2){
            cout << "Not enough expenses to sort." << endl;
            return;
        }

        //Bubble Sort
        for(int i = 0; i < count - 1; i++){
            for(int j = 0; j < count - i - 1; j++){

                //Compare the amounts of two expenses.
                if(expenses[j].getAmount() > expenses[j + 1].getAmount()){

                    //Swap the two Expense objects.
                    Expense temp = expenses[j];
                    expenses[j] = expenses[j + 1];
                    expenses[j + 1] = temp;
                }
            }    
        } 
       
        cout << "Expenses sorted by amount." << endl;
        
}