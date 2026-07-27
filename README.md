# 🏦 Bank Management System

Welcome! This is a clean, console-based **Bank Management System** built with love using C++. 

I created this project to turn abstract backend operations into a smooth, human-friendly command-line experience. It’s not just about passing variables around; it's about making a terminal program look, feel, and function like reliable, real-world software.

---

## ## ✨ What This Project Does

* **📋 Organized Dashboard**: View all registered clients in a perfectly aligned, clean table that's easy on the eyes.
* **➕ Safe Registration**: Add new accounts with smart checks in place—the system will gently stop you if you try to use an existing account number.
* **🔍 Instant Lookup**: Search for any client using their account number and instantly get their detailed profile on screen.
* **🔄 Smart Updates**: Easily modify a client's PIN code, full name, phone number, or current balance when things change.
* **❌ Stress-Free Deletion**: Delete records safely with an active "Are you sure?" confirmation step to prevent accidental loss.
* **💸 Smooth Transactions**:
  * **Deposit**: Instantly top up any account balance.
  * **Withdraw**: Cash out safely with automated balance checks that prevent overdrawing.
  * **Total Balances**: Get a complete financial overview with an aggregate sum of all client funds in the bank.
* **💾 Persistent Storage**: Everything is automatically synced to a `Clients.txt` file using a custom delimiter (`#//#`), so your data is saved even if you close the app or restart your machine.

---

---

## 💡 The Logic Behind It

To keep the application interfaces feeling snappy and clean, the program dynamically flashes and clears the console screen using `system("clear")` every time you navigate through menus. 

Under the hood, it converts raw lines of text into structured C++ data objects using a dedicated string utility (`StrLib`). This creates a reliable, tokenized parsing workflow where your text file acts as a lightweight, flat-file database.

---

## 📁 Project Architecture

```text
├── main.cpp         # The heart of the project (handles menus & system logic)
├── StrLib.h         # String helper header (custom parsing tools)
├── StrLib.cpp       # Implementation of string tokenization
└── Clients.txt      # The text file where all your data actually lives
```

---

## 🚀 Running the App Locally

If you want to try it out on your own machine, just follow these quick steps:

### 1. Clone this repository
```bash
git clone https://github.com
cd bank-management-system
```

### 2. Compile the files
Grab your favorite C++ compiler (like `g++`) and run:
```bash
g++ main.cpp StrLib.cpp -o bank_system -std=c++17
```

### 3. Launch it!
```bash
./bank_system
```

---

## 🗂️ How Data Looks Behind the Scenes

The program uses a special delimiter (`#//#`) to keep data safely separated inside the `Clients.txt` file without breaking internal formatting when names have spaces:
```text
A101#//#1234#//#John Doe#//#+123456789#//#5000.50
A102#//#5678#//#Jane Smith#//#+987654321#//#2500.00
```

---

## 👋 Connect With Me
I'm a developer who enjoys turning complex backend problems into neat, organized, and highly usable console applications. Feel free to explore the code, open an issue, or drop a star if you find this logic helpful!