# Bank Management System C++

A simple, efficient, and interactive Console-based Bank Management System built using C++. The project demonstrates fundamental programming concepts including Object-Oriented Logic, Structs, File Handling (Persistence), Vectors, and Input/Output stream manipulation.

## 🚀 Key Features

* **Client Management (CRUD):** Full operations to Create, Read, Update, and Delete client profiles.
* **Transactions Module:** Complete banking operations handling:
    * **Deposit:** Easily add secure amounts to client accounts.
    * **Withdraw:** Safely deduct amounts with real-time balance handling.
    * **Total Balances Report:** Displays a formatted tabular list of all client balances along with the Grand Total of the bank's assets.
* **User Management & Permissions (New ✨):** Advanced security layer securing the application:
    * **Secure Login:** Authentication shield restricting system access.
    * **Bitwise Permissions Control:** Modular access levels for users (Full Access, Manage Users, Transactions, Client CRUD).
    * **User Operations (CRUD):** Dedicated system to list, add, update, find, and safely delete system operators (with Admin deletion prevention).
* **Data Persistence:** Automatic reading and writing of client and user information using text-based flat files (`clients.txt` & `Users.txt`) with a custom delimiter (`#//#`).
* **Prevent Duplicate Records:** Real-time checking to ensure no two accounts share the same Account Number or Username.
* **Safe Execution Loops:** Submenus and main dashboards are designed to run seamlessly in a continuous loop without encountering Stack Overflow issues.

## 🛠️ Code Architecture & Concepts Used

* **Vectors & Structs:** Utilizes `std::vector`, custom `sClient`, and `sUser` structs for dynamic data storage and management.
* **Bitwise Operations:** Employs bitwise flags (`&` and `+`) to efficiently pack, assign, and validate multi-tiered user authorization tokens.
* **File I/O Stream:** Uses `std::fstream` combined with `ios::in`, `ios::out`, and `ios::app` flags for database mimicking.
* **String Manipulation:** Implements a custom `SplitString` utility to parse complex file lines into structured object variables.
* **Robust Input Validation:** Mitigates input-skipping bugs by handling stream buffers via `cin.ignore()` and clearing whitespace garbage.

## 💻 Visual Preview

```text
===========================================
		Main Menue Screen
===========================================
	[1] Show Client List.
	[2] Add New Client.
	[3] Delete Client.
	[4] Update Client Info.
	[5] Find Client.
	[6] Transactions. 
	[7] Manage Users. 
	[8] Logout.
===========================================
Choose From [1 to 8] ?