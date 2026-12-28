
# Inventory Stock & Reorder Alert System

## Project Overview
This project is developed using C programming language to manage inventory stock, sales, restocking operations, and reorder alerts.

## Features
1. Add new inventory items.
2. Display all inventory items.
3. Sell or issue stock.
4. Restock items using ID or name.
5. Generate reorder alert reports.
6. Calculate total inventory valuation.
7. Prevent duplicate item IDs.
8. Prevent selling more than available stock.

## Data Structure
The project uses an InventoryItem structure containing:
- itemId
- name[35]
- category[20]
- stock
- reorderLevel
- price

## Compilation

gcc inventory.c -o inventory

## Execution

Windows:
.\inventory.exe

Linux:
./inventory

## Sample Input and Output

### Adding an Item

Input:
1
101
Pen
Stationery
4
5
10

Output:
Item added successfully!

### Reorder Alert Report

Input:
5

Output:
===== REORDER REPORT =====
ID       Name    Stock    Suggested Qty
101      Pen     4        6

### Inventory Valuation

Input:
6

Output:
Total Inventory Valuation: Rs. 40.00

## Programming Language
C

## Project Type
C Programming Language Course Project
