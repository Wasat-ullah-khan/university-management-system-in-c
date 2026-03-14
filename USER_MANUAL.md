# User Manual

## Getting Started

To compile and run the University Management System on Windows, follow these steps:

1. **Compilation**
   Open your terminal and run:
   ```bash
   gcc university_management_system.c -o university_management
   ```

2. **Run the Program**
   ```bash
   ./university_management
   ```

## Main Features

### 1. Student Management
- **Add Student**: Record complete details including unique roll numbers and contact info.
- **Search & Display**: Quickly find student records by roll number or name.
- **Update/Delete**: Keep the database current by modifying or removing outdated records.

### 2. Attendance Management
- **Mark Daily Attendance**: Record students as Present, Absent, or on Leave.
- **Reporting**: View full history and calculated attendance percentages.
- **Alerts**: System notifies when a student falls below the required attendance threshold.

### 3. Grade Management
- **Detailed Scoring**: Record marks for assignments, midterms, and finals.
- **Automated Calculations**: The system automatically generates total marks and letter grades.
- **Transcripts**: Generate a complete semester-wise transcript for any student.

### 4. Teacher Management
- **Faculty Records**: Store IDs, departments, and emails.
- **Course Assignment**: Track which courses are assigned to each faculty member.

### 5. Fee Management
- **Payment Processing**: Record transaction details and generate unique receipts.
- **Defaulter Alerts**: Easily identify students with outstanding balances.

### 6. Reports & Utilities
- **Analytical Reports**: Generate lists for top performers, probation students, and fee defaulters.
- **Data Persistence**: All records are saved to files automatically upon exit.
- **CSV Export**: Export student lists for use in Excel or other office software.

## Critical Guidelines
- **Save on Exit**: Always use the **0 (Exit)** option to ensure all data is correctly saved to the database.
- **Input Validation**: Ensure roll numbers and emails follow the standard format for accurate record-keeping.
- **Backups**: Use the utility menu to create periodic backups of your data files.

---
**Authors: Dil Jan Khan and Wasat Ullah**
BCS Semester 2 | Programming Fundamentals Project
