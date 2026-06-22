# 🏦 Bank Project (C++)

A simple, efficient, and interactive Console-based Bank Management System built using **C++**. The project demonstrates fundamental programming concepts including Object-Oriented Logic, Structs, File Handling (Persistence), Vectors, and Input/Output stream manipulation.

---

## 🚀 Key Features

* **Client Management:** Full CRUD operations (Create, Read, Update, Delete) for client profiles.
* **Data Persistence:** Automatic reading and writing of client information using text-based flat files (`Clients.txt`) with a custom delimiter (`#//#`).
* **Prevent Duplicate Records:** Real-time checking to ensure no two accounts share the same Account Number.
* **Formatted Reports:** Clean, tabular, and perfectly aligned data presentation using `setw` and input streams validation.
* **Safe Execution Loop:** Designed to run seamlessly in a continuous loop without encountering Stack Overflow issues.

---

## 🛠️ Code Architecture & Concepts Used

* **Vectors & Structs:** Utilizes `std::vector` and custom `struct sClient` for dynamic data storage and management.
* **File I/O Stream:** Uses `std::fstream` combined with `ios::in`, `ios::out`, and `ios::app` flags for database mimicking.
* **String Manipulation:** Implements a custom `SplitString` utility to parse complex file lines into structured object variables.
* **Robust Input Validation:** Mitigates input-skipping bugs by handling stream buffers via `cin.ignore()` and clearing whitespace garbage.

---

## 💻 Visual Preview

===========================================
		Main Menue Screen
===========================================
	[1] Show Client List.
	[2] Add New Client.
	[3] Delete Client.
	[4] Update Client Info.
	[5] Find Client.
	[6] Exit.
===========================================
Choose From [1 to 6] ?