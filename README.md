# CSC305_KolejCare
# KolejCare: University Residential College Room Allocation System

A group project for **CSC305 (Programming Paradigms)** — Semester 202604, Class `RCDCS1104A` (`CDCS110`), UiTM.  
**Lecturer:** Madam Hanisah

## Overview
**KolejCare** manages university residential college room allocations, student electrical appliance registrations, and semester hostel fee calculations. To compare programming paradigms, the system is implemented in two versions with identical functionality:
- **Imperative Programming (C):** Uses `struct Resident`, parallel/record arrays, and modular functions (`KolejCare_C/KolejCare.c`).
- **Object-Oriented Programming (Java):** Uses encapsulation, abstraction, inheritance, and polymorphism across `HostelResident`, `TripleRoomResident`, `QuadRoomResident`, and `HostelSystem` (`KolejCare_Java/`).

## Key Features
- **Add Resident:** Registers a student with input validation, duplicate Student ID checks, and automatic fee calculation.
- **Search Resident:** Looks up resident details by Student ID.
- **Update Resident:** Modifies existing room or electrical appliance details and recalculates the total fee.
- **Delete Resident:** Removes a resident record by Student ID.
- **College Summary Report:** Displays total residents by room category, total appliances, and overall fees collected.
- **File Persistence:** Automatically loads and saves resident records to `residents.txt`.

## Fee Structure
| Item | Rate (RM) |
| :--- | :---: |
| 3-Person Room (`TripleRoomResident`) | 315.00 / semester |
| 4-Person Room (`QuadRoomResident`) | 210.00 / semester |
| Electrical Appliance Registration | 10.00 / item |

## Project Structure
```text
CSC305_KolejCare/
├── .gitignore
├── README.md
├── KolejCare_C/
│   └── KolejCare.c
└── KolejCare_Java/
    ├── HostelResident.java
    ├── TripleRoomResident.java
    ├── QuadRoomResident.java
    └── HostelSystem.java
```

## How to Compile & Run

### C Version (`KolejCare_C`)
```bash
cd KolejCare_C
gcc KolejCare.c -o KolejCare
./KolejCare
```
*(On Windows PowerShell, run `.\KolejCare.exe`.)*

### Java Version (`KolejCare_Java`)
Run these commands from the **root `CSC305_KolejCare` folder** (because all Java classes use `package KolejCare_Java;`):
```bash
javac KolejCare_Java/*.java
java KolejCare_Java.HostelSystem
```

## Team Members & Task Division
| Name | Student ID | Responsibilities |
| :--- | :---: | :--- |
| **Malisa Faqihah** | 2025135411 | Data model (`struct Resident` & OOP class hierarchy), fee calculation, `addResident()`, C menu skeleton, screenshots & final formatting |
| **Muhammad Harris Hakim** | 2025134285 | `findResidentIndex()`, `searchResident()`, `updateResident()`, `deleteResident()`, Introduction & C Program Process |
| **Mirrah Nabihah** | 2025111723 | `generateReport()`, `saveToFile()`, `loadFromFile()`, Java `HostelSystem` attributes & `main()`, Java Program Process & Conclusion |