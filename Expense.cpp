#include "Expense.h"

// Expense Class Implementation
// This file contains the constructor, setters, and getters for the Expense class.

// Default Constructor
// Initializes all member variables when an Expense object is created.
Expense::Expense()
{
    description = "";
    category = "";
    date = "";
    amount = 0.0;
}

// Setters
// Store information inside an Expense object.

// Sets the description of the expense.
void Expense::setDescription(string newDescription)
{
    description = newDescription;
}

// Sets the category of the expense.
void Expense::setCategory(string newCategory)
{
    category = newCategory;
}

// Sets the date of the expense.
void Expense::setDate(string newDate)
{
    date = newDate;
}

// Sets the amount of money spent.
void Expense::setAmount(double newAmount)
{
    amount = newAmount;
}

// Getters
// Return information stored inside an Expense object.

// Returns the description.
string Expense::getDescription()
{
    return description;
}

// Returns the category.
string Expense::getCategory()
{
    return category;
}

// Returns the date.
string Expense::getDate()
{
    return date;
}

// Returns the amount.
double Expense::getAmount()
{
    return amount;
}