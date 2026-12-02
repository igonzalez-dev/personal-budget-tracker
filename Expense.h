#ifndef EXPENSE_H
#define EXPENSE_H

// Expense Class
// Stores information about one expense entered by the user.

#include <iostream>
#include <string>

using namespace std;

class Expense
{
private:
    // Information for each expense.
    string description; // What the expense was for.
    string category;    // Type of expense, like food.
    string date;        // Date of the expense.
    double amount;      // Money spent

public:
    // Default constructor
    Expense();

    // Setters - Used to change expense information.
    void setDescription(string);
    void setCategory(string);
    void setDate(string);
    void setAmount(double);

    // Getters - Used to retrieve expense information.
    string getDescription();
    string getCategory();
    string getDate();
    double getAmount();
};

#endif