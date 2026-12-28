
# Inventory Stock & Reorder Alert System

## Project Overview
This project is a C language-based inventory management system used to manage store stock, sales, restocking operations, and reorder alerts.

## Features
- Add new inventory items.
- Prevent duplicate item IDs.
- Display all inventory items.
- Sell or issue stock.
- Restock items using ID or name.
- Generate reorder alert reports.
- Calculate total inventory valuation.
- Validate stock quantities.

## Data Structure
The project uses a structure named InventoryItem containing:
- itemId
- name
- category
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

## Sample Input
1
101
Pen
Stationery
10
5
10
5
7

## Sample Output
Item added successfully!

===== REORDER REPORT =====
ID       Name                 Stock      Suggested Qty
101      Pen                  10         (No alert)

Thank you for using Inventory System!

## Language
C Programming Language
