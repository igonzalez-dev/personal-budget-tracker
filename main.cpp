
#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <cmath>
#include "Expense.h"

using namespace std;

// Main Program
// Allows the user to track expenses and manage a monthly budget.
// Function Declarations
bool addExpense(Expense expenses[], int &count, int size);
void viewExpenses(Expense expenses[], int count);
void sortExpenses(Expense expenses[], int count);
void setMonthlyBudget(double &monthlyBudget);
void viewMonthlyBudget(Expense expenses[], int count, double monthlyBudget);
bool resetMonth(Expense expenses[], int &count, double &monthlyBudget);
void saveInformation(Expense expenses[], int count, double monthlyBudget);
bool loadInformation(Expense expenses[], int &count, int size, double &monthlyBudget);

int main()
{

    // Array that stores up to 100 Expense objects.
    const int SIZE = 100;
    Expense expenses[SIZE];

    // Number of expenses stored and menu selection.
    int count = 0;
    int choice = 0;

    // Monthly budget. Zero means no budget has been set.
    double monthlyBudget = 0.0;

    // Load saved information before displaying the menu.
    if (!loadInformation(expenses, count, SIZE, monthlyBudget))
    {
        cout << "Cannot load saved data. The file will not be overwritten." << endl;
        return 1;
    }

    // Main Menu
    // Repeats until the user chooses Exit.
    do
    {
        cout << "\nPERSONAL BUDGET AND EXPENSE TRACKER" << endl;
        cout << "1. Add expense" << endl;
        cout << "2. View expenses" << endl;
        cout << "3. Sort Expenses by Amount" << endl;
        cout << "4. Set Monthly Budget" << endl;
        cout << "5. View Monthly Budget" << endl;
        cout << "6. Reset Month" << endl;
        cout << "7. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        // Check if the user entered a number.
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice. Enter a number." << endl;
            choice = 0;
        }
        else
        {
            cin.ignore(1000, '\n');

            // Choose which function to run.
            // Automatically save after changes to the stored information.
            switch (choice)
            {
            case 1:
                if (addExpense(expenses, count, SIZE))
                {
                    saveInformation(expenses, count, monthlyBudget);
                }
                break;

            case 2:
                viewExpenses(expenses, count);
                break;

            case 3:
                sortExpenses(expenses, count);
                if (count >= 2)
                {
                    saveInformation(expenses, count, monthlyBudget);
                }
                break;

            case 4:
                setMonthlyBudget(monthlyBudget);
                saveInformation(expenses, count, monthlyBudget);
                break;

            case 5:
                viewMonthlyBudget(expenses, count, monthlyBudget);
                break;

            case 6:
                if (resetMonth(expenses, count, monthlyBudget))
                {
                    saveInformation(expenses, count, monthlyBudget);
                }
                break;

            case 7:
                cout << "Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice. Choose 1 through 7." << endl;
            }
        }

    } while (choice != 7);

    return 0;
}

// Add Expense Function
// Adds one expense to the array.
bool addExpense(Expense expenses[], int &count, int size)
{

    // Check if there is room for another expense.
    if (count >= size)
    {
        cout << "The expense list is full." << endl;
        return false;
    }

    // Variables for the expense information.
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
    do
    {
        cout << "Enter amount: ";
        cin >> amount;

        // Check if the user entered something other than a number.
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid amount. Please enter a number." << endl;
            amount = 0;
        }
        else
        {
            cin.ignore(1000, '\n');

            // Round the amount to the nearest cent before storing it.
            amount = round(amount * 100.0) / 100.0;

            // Check if the number is positive.
            if (amount <= 0)
            {
                cout << "Amount must be greater than 0." << endl;
            }
        }

    } while (amount <= 0);

    // Store information in the current Expense object.
    expenses[count].setDescription(description);
    expenses[count].setCategory(category);
    expenses[count].setDate(date);
    expenses[count].setAmount(amount);

    // Increase the number of saved expenses.
    count++;

    cout << "Expense added successfully." << endl;
    return true;
}

// View Expenses Function
// Displays every expense that has been entered.
void viewExpenses(Expense expenses[], int count)
{

    // Check if the array has any entered expenses.
    if (count == 0)
    {
        cout << "No expenses entered yet." << endl;
        return;
    }

    cout << "\nExpense List" << endl;
    cout << "--------------------" << endl;
    cout << fixed << setprecision(2);

    // Display each expense stored in the array.
    for (int i = 0; i < count; i++)
    {

        cout << "\nExpense " << i + 1 << endl;
        cout << "Description: " << expenses[i].getDescription() << endl;
        cout << "Category: " << expenses[i].getCategory() << endl;
        cout << "Date: " << expenses[i].getDate() << endl;
        cout << "Amount: $" << expenses[i].getAmount() << endl;
    }
}

// Bubble Sort Function
// Sorts expenses by amount, from smallest to largest.
void sortExpenses(Expense expenses[], int count)
{

    // Check if there are enough expenses to sort.
    if (count < 2)
    {
        cout << "Not enough expenses to sort." << endl;
        return;
    }

    // Bubble Sort
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {

            // Compare the amounts of two expenses.
            if (expenses[j].getAmount() > expenses[j + 1].getAmount())
            {

                // Swap the two Expense objects.
                Expense temp = expenses[j];
                expenses[j] = expenses[j + 1];
                expenses[j + 1] = temp;
            }
        }
    }

    cout << "Expenses sorted by amount." << endl;
}

// Set Monthly Budget Function
// Allows the user to enter or update the monthly budget.
void setMonthlyBudget(double &monthlyBudget)
{

    double newBudget = 0.0;

    // Keep asking until the user enters a positive amount.
    do
    {
        cout << "Enter monthly budget: $";
        cin >> newBudget;

        // Check if the user entered a valid number.
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid budget. Please enter a number." << endl;
            newBudget = 0;
        }
        else
        {
            cin.ignore(1000, '\n');

            // Round the budget to the nearest cent before storing it.
            newBudget = round(newBudget * 100.00) / 100.0;

            if (newBudget <= 0)
            {
                cout << "Budget must be greater than 0." << endl;
            }
        }
    } while (newBudget <= 0);

    // Store the new monthly budget.
    monthlyBudget = newBudget;

    cout << fixed << setprecision(2);
    cout << "Monthly budget set to $" << monthlyBudget << endl;
}

// View Monthly Budget Function
// Calculates total spending, remaining budget, and displays budget warnings.
void viewMonthlyBudget(Expense expenses[], int count, double monthlyBudget)
{
    // Check if a monthly budget has been set.
    if (monthlyBudget <= 0)
    {
        cout << "No monthly budget has been set." << endl;
        return;
    }

    // Calculate spending in whole cents to avoid decimal rounding errors.
    double totalCents = 0.0;
    double budgetCents = round(monthlyBudget * 100.0);

    for (int i = 0; i < count; i++)
    {
        totalCents += round(expenses[i].getAmount() * 100.0);
    }

    // Convert the totals back to dollars for display.
    double totalSpent = totalCents / 100.0;
    double remaining = (budgetCents - totalCents) / 100.0;

    // Display budget information.
    cout << fixed << setprecision(2);
    cout << "\nMonthly Budget Summary" << endl;
    cout << "--------------------" << endl;
    cout << "Monthly Budget: $" << monthlyBudget << endl;
    cout << "Total Spent: $" << totalSpent << endl;
    cout << "Remaining: $" << remaining << endl;

    // Check the current budget status.
    if (totalCents > budgetCents)
    {
        cout << "Warning: You are over your monthly budget!" << endl;
    }
    else if (totalCents == budgetCents)
    {
        cout << "You have reached your monthly budget." << endl;
    }
    else if (totalCents >= budgetCents * 0.80)
    {
        // Warn the user when spending reaches 80% of the monthly budget.
        cout << "Warning: You have used 80% or more of your monthly budget." << endl;
    }
    else
    {
        cout << "You are within your monthly budget." << endl;
    }
}

// Reset Month Function
// Clears all expenses and the current monthly budget.
bool resetMonth(Expense expenses[], int &count, double &monthlyBudget)
{

    char confirm;

    // Warn the user before clearing information.
    cout << "\nWARNING: This will clear all expenses and the monthly budget." << endl;
    cout << "Are you sure you want to reset? (Y/N): ";
    cin >> confirm;
    cin.ignore(1000, '\n');

    // Only reset if the user confirms.
    if (confirm == 'Y' || confirm == 'y')
    {

        // Clear the stored Expense objects.
        for (int i = 0; i < count; i++)
        {
            expenses[i] = Expense();
        }

        // Reset the expense count and monthly budget.
        count = 0;
        monthlyBudget = 0.0;

        cout << "Monthly information reset successfully." << endl;
        return true;
    }
    else
    {
        cout << "Reset canceled." << endl;
        return false;
    }
}

// Save Information Function
// Writes the current monthly budget and expenses to a text file.
void saveInformation(Expense expenses[], int count, double monthlyBudget)
{
    ofstream outFile("budgetData.txt");

    // Check if the file opened successfully.
    if (!outFile)
    {
        cout << "Unable to open the file for saving." << endl;
        return;
    }

    // Save the budget and number of expenses first.
    outFile << fixed << setprecision(2);
    outFile << monthlyBudget << endl;
    outFile << count << endl;

    // Save all information for each entered expense.
    for (int i = 0; i < count; i++)
    {
        outFile << expenses[i].getDescription() << endl;
        outFile << expenses[i].getCategory() << endl;
        outFile << expenses[i].getDate() << endl;
        outFile << expenses[i].getAmount() << endl;
    }

    outFile.close();

    // Check if the information was saved successfully.
    if (outFile.fail())
    {
        cout << "Error saving information." << endl;
    }
    else
    {
        cout << "Information saved successfully." << endl;
    }
}

// Load Information Function
// Restores the monthly budget and expenses from the text file.
bool loadInformation(Expense expenses[], int &count, int size, double &monthlyBudget)
{
    ifstream inFile("budgetData.txt");

    // A new tracker may not have a saved file yet.
    if (!inFile)
    {
        cout << "No saved information could be opened." << endl;
        return true;
    }

    double savedBudget;
    int savedCount;

    // Read the budget and check that the expense count fits the array.
    if (!(inFile >> savedBudget >> savedCount) || savedBudget < 0 ||
        savedCount < 0 || savedCount > size)
    {
        cout << "Invalid saved budget or expense count." << endl;
        return false;
    }
    inFile.ignore(1000, '\n');

    // Read each expense in the same order used when saving.
    for (int i = 0; i < savedCount; i++)
    {
        string description;
        string category;
        string date;
        double amount;

        if (!getline(inFile, description) || !getline(inFile, category) ||
            !getline(inFile, date) || !(inFile >> amount) || amount < 0)
        {
            cout << "Error reading saved expenses." << endl;
            return false;
        }
        inFile.ignore(1000, '\n');

        // Restore the information using the Expense setters.
        expenses[i].setDescription(description);
        expenses[i].setCategory(category);
        expenses[i].setDate(date);
        expenses[i].setAmount(amount);
    }

    // Update the original variables after reading all expenses.
    count = savedCount;
    monthlyBudget = savedBudget;

    inFile.close();
    cout << "Information loaded successfully." << endl;
    return true;
}
