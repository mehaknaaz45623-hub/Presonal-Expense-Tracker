#!/bin/bash

FILE="data/expenses.txt"

while true
do
    echo ""
    echo "================================"
    echo "     PERSONAL EXPENSE TRACKER"
    echo "================================"
    echo "1. Add Expense"
    echo "2. View All Expenses"
    echo "3. Search Expense"
    echo "4. Calculate Total Expenses"
    echo "5. Count Expenses"
    echo "6. Exit"
    echo "================================"

    read -p "Enter your choice: " choice

    case $choice in

        1)
            read -p "Enter Date (DD-MM-YYYY): " date
            read -p "Enter Category: " category
            read -p "Enter Description: " desc
            read -p "Enter Amount: " amount

            if [[ "$amount" =~ ^[0-9]+([.][0-9]+)?$ ]]; then
                echo "$date,$category,$desc,$amount" >> "$FILE"
                echo "Expense added successfully!"
            else
                echo "Invalid amount!"
            fi
            ;;

        2)
            echo "---- ALL EXPENSES ----"
            cat "$FILE"
            ;;

        3)
            read -p "Enter category to search: " category

            if grep -i "$category" "$FILE"; then
                echo "Search completed."
            else
                echo "No matching expense found."
            fi
            ;;

        4)
            awk -F',' '{sum += $4}
            END {print "Total Expenses: Rs.", sum}' "$FILE"
            ;;

        5)
            echo "Number of Expenses:"
            wc -l < "$FILE"
            ;;

        6)
            echo "Thank you for using Personal Expense Tracker!"
            exit
            ;;

        *)
            echo "Invalid choice! Please try again."
            ;;

    esac
done
