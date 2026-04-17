
📘 Customer Support Ticket System (C)
🧾 Overview

This project is a file-based ticket management system written in C that allows users to:

Create support tickets
View all tickets
Update ticket status
Delete tickets

The system uses binary file storage (tickets.dat) to persist data, making it lightweight and fast without requiring a database.

🧠 Core Concept

Each ticket is stored as a fixed-size structure in a binary file. This allows:

Efficient read/write operations
Direct memory mapping of records
Easy updates using file pointers (fseek)
🧱 Data Structure
struct Ticket {
    int id;
    char name[50];
    char issue[100];
    char status[20];
};
Field Breakdown
Field	Type	Description
id	int	Unique identifier for each ticket
name	char[50]	Customer name
issue	char[100]	Description of the problem
status	char[20]	Ticket state (e.g., Open, Closed)

👉 Fixed-size arrays ensure consistent record size, which is critical for binary file operations.

📁 File Handling Strategy
File Used:
#define FILE_NAME "tickets.dat"
Why Binary File?
Faster than text parsing
Stores struct directly (no serialization needed)
Compact and consistent
⚙️ Function Breakdown
🔹 1. createTicket()
Purpose:

Adds a new ticket to the system.

Flow:
Opens file in append binary mode (ab)
Takes user input:
Ticket ID
Name
Issue

Sets default status:

strcpy(t.status, "Open");

Writes struct directly to file:

fwrite(&t, sizeof(t), 1, fp);
Key Insight:
fgets() is used instead of scanf() for strings to allow spaces.
getchar() clears newline buffer after integer input.
🔹 2. viewTickets()
Purpose:

Displays all stored tickets.

Flow:
Opens file in read binary mode (rb)

Reads records sequentially:

while (fread(&t, sizeof(t), 1, fp))
Prints each ticket
Important Detail:
Loop continues until fread() returns 0 (EOF reached)
🔹 3. updateTicket()
Purpose:

Updates the status of a specific ticket.

Flow:
Opens file in read/write binary mode (rb+)
Searches ticket by ID
If found:
Takes new status input

Moves file pointer back:

fseek(fp, -sizeof(t), SEEK_CUR);
Overwrites existing record
Key Concept: 🔁 In-place Update
Instead of rewriting the whole file, it rewinds and overwrites only the matched record
🔹 4. deleteTicket()
Purpose:

Deletes a ticket by ID.

Flow:
Opens:
Original file (rb)
Temporary file (wb)
Copies all records except the one to delete

Replaces original file:

remove(FILE_NAME);
rename("temp.dat", FILE_NAME);
Key Concept: 🧹 File Reconstruction
Since binary files don’t support direct deletion, we:
Copy valid records
Replace the original file
🔹 5. main()
Purpose:

Menu-driven interface.

Loop:
while (1)
Options:
Create Ticket
View Tickets
Update Ticket
Delete Ticket
Exit
Control Flow:

Uses switch-case to call appropriate functions.

🧮 Memory & File Mechanics
🔸 fwrite() / fread()
Writes/reads raw bytes
Works directly with struct memory layout
🔸 fseek()
Moves file pointer
Used for updating specific records
🔸 Record Size

Each record size:

sizeof(struct Ticket)

This ensures:

Predictable offsets
Easy navigation inside file
⚠️ Edge Cases & Limitations
❗ Input Issues
scanf("%s", t.status) stops at whitespace → cannot handle multi-word status
fgets() includes newline (\n)
❗ No Validation
Duplicate IDs are allowed
No input sanitization
❗ File Errors
No checks for fopen() failure in some functions
🛠️ Suggested Improvements
🔹 Validation
Prevent duplicate ticket IDs
Validate user input
🔹 Better Status Handling

Use:

fgets(t.status, sizeof(t.status), stdin);
🔹 Error Handling

Check file pointers:

if (!fp) {
    perror("File error");
    return;
}
🔹 Search Feature

Add function to search ticket by ID or name

🔹 UI Improvements
Clear formatting
Colored output (platform-dependent)
🧪 Example Workflow
1 → Create Ticket
Enter ID: 101
Enter Name: John
Enter Issue: Login problem

2 → View Tickets
ID: 101
Name: John
Issue: Login problem
Status: Open

3 → Update Ticket
Enter ID: 101
Enter new status: Closed

4 → Delete Ticket
Enter ID: 101
🧰 Compilation & Execution
Compile:
gcc ticket_system.c -o ticket_system
Run:
./ticket_system

📦 File Output

After execution, a file will be created:

tickets.dat

This file contains:

Binary representation of all tickets
Not human-readable
🧩 Design Philosophy

This project demonstrates:

Low-level file handling
Struct-based data persistence
Manual memory and file control
CRUD operations without a database
🚀 Summary

This is a classic systems-level implementation of a CRUD application using:

Binary files instead of databases
Structs instead of schemas
File pointers instead of queries

It’s a strong foundation for understanding:

Operating system file handling
Data persistence in C
Memory-aligned storage


<img width="519" height="270" alt="Screenshot 2026-04-17 130155" src="https://github.com/user-attachments/assets/72b20c49-85ff-48a1-99ef-09eee14fe7b7" />
<img width="600" height="305" alt="Screenshot 2026-04-17 130128" src="https://github.com/user-attachments/assets/b844a744-d63f-46f6-94cb-f52232c6146d" />
<img width="397" height="197" alt="Screenshot 2026-04-17 131019" src="https://github.com/user-attachments/assets/570497d6-71ce-47db-ae07-fccf695818ee" />
<img width="453" height="206" alt="Screenshot 2026-04-17 131038" src="https://github.com/user-attachments/assets/7ece3f24-2802-470c-8c61-b51fd91db9c6" />



