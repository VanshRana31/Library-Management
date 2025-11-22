# 📚 Library Book Management System (Using Singly Linked List & Stack)

### 🎓 Course: Data Structures (ENCS205)
**Semester:** 3rd  
**Programme:** B.Tech (CSE)  
**Assignment No.:** 02  
**Theme:** Linear Data Structures – Single Linked List and Stack  
**Student Name:** Vansh Rana  
**Session:** 2025–26  

---

## 🧩 Project Overview
This project is a **console-based Library Book Management System** designed as part of my Data Structures assignment.  
It demonstrates how **Singly Linked Lists** can be used to manage a dynamic collection of books and how a **Stack** can be used to perform **undo operations** for book issue or return transactions.

The project simulates a small library system that allows adding, deleting, issuing, and returning books, along with an undo feature for the most recent transaction.

---

## ⚙️ Features Implemented
| Feature | Data Structure Used | Description |
|----------|--------------------|--------------|
| ➕ Insert Book | Singly Linked List | Dynamically adds a new book to the library |
| ❌ Delete Book | Singly Linked List | Removes a book using its BookID |
| 🔍 Search Book | Singly Linked List | Searches for a book record |
| 📕 Issue / 📗 Return Book | Stack | Pushes transactions (ISSUE / RETURN) to allow undo |
| ⏪ Undo Transaction | Stack Pop | Reverts the last transaction performed |
| 📖 Display Books | SLL Traversal | Displays the list of all available books |
| 🧾 View Transactions | Stack Traversal | Shows the history of recent transactions |

---

## 🧠 Data Structure Design

### 1️⃣ **Book Record (Node Structure)**
Each book is represented as a node in a singly linked list:
```cpp
struct Book {
    int bookID;
    string bookTitle;
    string authorName;
    string status;  // Available / Issued
    Book* next;
};
