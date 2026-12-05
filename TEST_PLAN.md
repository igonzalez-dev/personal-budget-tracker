# Personal Budget and Expense Tracker - Test Plan

## Testing Method

The program was tested manually as each feature was developed. Different values were entered to check if the program worked correctly. Errors found during testing were corrected and tested again.

## Test Results

| Test ID | Feature | Test Performed | Expected Result | Actual Result | Status |
|---|---|---|---|---|---|
| T01 | Add and view expenses | Enter and view several expenses. | All expense information is displayed. | Expenses were displayed correctly. | Pass |
| T02 | Invalid amount | Enter a negative expense amount. | Reject the amount and ask again. | The program requested a new amount. | Pass |
| T03 | Sort expenses | Sort expenses of $120, $45, $150, and $85. | Sort from smallest to largest. | Displayed $45, $85, $120, and $150. | Pass |
| T04 | Set monthly budget | Set and update the monthly budget. | Store the new budget. | The budget was updated correctly. | Pass |
| T05 | Budget calculation | Set a $500 budget with $400 in expenses. | Display $100 remaining. | Displayed $100 remaining. | Pass |
| T06 | Budget warning | Spend 80 percent of the monthly budget. | Display the 80 percent warning. | The correct warning was displayed. | Pass |
| T07 | Budget reached | Spend exactly the monthly budget. | Display the budget reached message. | Pending final verification. | Pending |
| T08 | Over budget | Spend more than the monthly budget. | Display the over-budget warning. | Pending final verification. | Pending |
| T09 | Save and load | Save information, close the program, and reopen it. | Restore the expenses and budget. | Saved information was restored. | Pass |
| T10 | Cancel reset | Select Reset Month and enter N. | Keep all existing information. | Information remained unchanged. | Pass |
| T11 | Confirm reset | Select Reset Month and enter Y. | Clear expenses and the monthly budget. | Expenses and budget were reset. | Pass |

## Testing Evidence

The screenshots in the README show the sorted expenses, monthly budget calculations, and the 80 percent budget warning.