customer support system

## 📌 Overview

This is a simple **Customer Support Ticket System** written in C that performs basic CRUD (Create, Read, Update, Delete) operations. The system allows users to manage support tickets using a command-line interface and stores data in a binary file.

---

## ⚙️ Features

* Create new support tickets
* View all existing tickets
* Update ticket status
* Delete tickets
* Persistent storage using file handling

---

## 🧱 Data Structure

Each ticket contains:

* `id` → Unique ticket ID
* `name` → Customer name
* `issue` → Description of the issue
* `status` → Current status (default: Open)

---

## 📂 File Storage

* Data is stored in a binary file named:

  ```
  tickets.dat
  ```
* Temporary file (`temp.dat`) is used during deletion.

---

## 🖥️ How to Compile

Use any C compiler like GCC:

```bash
gcc ticket_system.c -o ticket_system
```

---

## ▶️ How to Run

```bash
./ticket_system
```

---

## 📋 Menu Options

```
1. Create Ticket
2. View Tickets
3. Update Ticket
4. Delete Ticket
5. Exit
```

---

## 🔄 Functionality Details

### 1. Create Ticket

* Takes input from user
* Saves ticket into `tickets.dat`
* Default status is set to "Open"

### 2. View Tickets

* Reads all records from file
* Displays ticket details

### 3. Update Ticket

* Searches ticket by ID
* Updates status field

### 4. Delete Ticket

* Copies all records except selected ID into a temp file
* Replaces original file

---

## ⚠️ Limitations

* No validation for duplicate IDs
* Basic input handling (may need refinement)
* No search/filter functionality
* Single-user system only

---

## 🚀 Future Improvements

* Add ticket priority (Low/Medium/High)
* Implement search by ID or name
* Add timestamps (created/updated)
* Improve input validation
* Build GUI version
* Integrate database (e.g., SQLite)

---

## 📜 License


This project is open-source and free to use for learning purposes.

---


Developed as a simple demonstration of file handling and CRUD operations in C.

<img width="519" height="270" alt="Screenshot 2026-04-17 130155" src="https://github.com/user-attachments/assets/72b20c49-85ff-48a1-99ef-09eee14fe7b7" />
<img width="600" height="305" alt="Screenshot 2026-04-17 130128" src="https://github.com/user-attachments/assets/b844a744-d63f-46f6-94cb-f52232c6146d" />


