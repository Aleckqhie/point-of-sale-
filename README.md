
# 💳 POS Payment Processing System

A C++-based **Point of Sale (POS) Payment Processing System** that supports multiple payment methods: Cash, Credit Card, Debit Card, and Mobile Payments.
This project demonstrates object-oriented programming, pointer usage, STL containers, file handling, and error management.

---

## 🚀 Features
- 💰 **Cash Payments** – Calculates and displays change.
- 💳 **Credit/Debit Card Payments** – Validates card details and simulates authorization.
- 📱 **Mobile Payments** – Supports PayPal, Apple Pay, Google Pay.
- 🧾 **Transaction Logging** – Records completed transactions in `transactions.txt`.
- 🪵 **Error Logging** – Logs failed transactions in `payment_errors.log`.
- 💾 **Binary Backup** – Optional daily transaction summaries in `summary.bin`.
- ⚠️ **Error Handling & Validation** – Custom error messages and input validation.

---

## 🧰 Technologies Used
- **Language:** C++  
- **Libraries:** `<iostream>`, `<fstream>`, `<vector>`, `<map>`, `<string>`, `<ctime>`  
- **Concepts:** Classes, Pointers, File I/O, STL Containers, Exception Handling  

---

## 🗂️ Project Structure
```
pos-payment-system/
├── pos_payment_system.cpp     ← Main source code
├── README.md                  ← Project documentation
├── .gitignore                 ← Files to ignore in Git
├── LICENSE                    ← MIT License
├── transactions.txt           ← Successful transactions (auto-generated)
├── payment_errors.log         ← Failed transactions log (auto-generated)
└── summary.bin                ← Binary daily summary (optional)
```

---

## ⚙️ How to Compile and Run

### Using Terminal / Command Line
```bash
g++ pos_payment_system.cpp -o pos_payment_system
./pos_payment_system
```

### Using IDE (Code::Blocks / VS Code)
1. Create a **new C++ project**.
2. Add `pos_payment_system.cpp` to the project.
3. Build and run.

---

## 🧮 Sample Outputs

### ✅ Successful Cash Payment
```
=== CASH PAYMENT ===
Amount Due: $45.50
Cash Tendered: $50.00
Change Due: $4.50
Payment Status: APPROVED
Transaction ID: PAY-1001
Thank you for your purchase!
```

### ❌ Declined Card Payment
```
=== DEBIT CARD PAYMENT ===
Amount: $89.99
Card Number: **** **** **** 5678
ERROR: Payment Declined
Reason: Insufficient Funds
Please use alternative payment method
```

### ✅ Mobile Payment
```
=== MOBILE PAYMENT ===
Provider: PayPal
Amount: $32.25
Authorization Code: AUTH-7B92X8
Status: COMPLETED
```

---

## 👨‍💻 Author
**Your Name**  
💼 [GitHub Profile](https://github.com/your-username)  

---

## 📜 License
This project is licensed under the [MIT License](LICENSE).
