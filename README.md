# Online Examination System in C

## 1. Project Overview

The **Online Examination System** is a console-based application developed using the C programming language. It is designed to manage student information, subjects, examination questions, exams, and examination results.

The system provides separate functionalities for administrators and students. It uses file handling to store and manage data permanently through binary files.

## 2. Project Objectives

- Manage student registration and information.
- Maintain subject records.
- Create and manage examination questions.
- Organize exams based on subjects.
- Allow students to participate in examinations.
- Automatically evaluate student answers.
- Generate and store examination results.
- Provide students with their previous results and performance summaries.

## 3. Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Development Environment:** Code::Blocks / Visual Studio Code
- **Storage:** Binary File Handling
- **Libraries:** `stdio.h`, `stdlib.h`, `string.h`, `ctype.h`

## 4. Main Features

### Admin Management
- Admin login authentication.
- Add, view, update, and delete student records.
- Manage subjects.
- Search students by ID.
- Count registered students.

### Examination Management
- Add, view, update, and delete questions.
- Create examinations.
- View available examinations.
- Search questions and exams.
- Count questions by subject.
- Validate subject and question information.

### Student & Result Management
- Student registration and login.
- View student profile.
- Change account password.
- Participate in available examinations.
- Automatic answer checking.
- Calculate examination scores and percentages.
- Display pass/fail status.
- View previous examination results.
- Generate performance summaries.

## 5. Project Structure

```text
Online-Examination-System/
│
├── main.c
├── README.md
│
├── students.dat
├── subjects.dat
├── questions.dat
├── exams.dat
├── results.dat
│
├── temp.dat
└── temp_q.dat
```

**Note:** The `.dat` files are generated automatically when the application stores data. Temporary files are used during record deletion.

## 6. How to Run the Project

### Step 1: Clone the Repository

```bash
git clone https://github.com/farhanasultana056/Online-Examination-System.git
```

### Step 2: Open the Project Folder

```bash
cd Online-Examination-System
```

### Step 3: Compile the Program

```bash
gcc main.c -o exam_system
```

### Step 4: Run the Application

For Windows:

```bash
exam_system.exe
```

For Linux:

```bash
./exam_system
```

## 7. Admin Login Information

The application includes a predefined administrator login.

| Field | Credentials |
|---|---|
| Username | admin |
| Password | 1234 |

**Note:** These are default credentials defined in the source code.

## 8. Main Menu

After running the program, the following main menu appears:

```text
====================================
      ONLINE EXAMINATION SYSTEM
====================================
1. Admin Management
2. Examination Management
3. Student & Result Portal
0. Exit

Enter choice:
```

Users can select the required option to access different system functionalities.

## 9. Data Storage

The application uses binary file handling to store records permanently.

| File Name | Purpose |
|---|---|
| students.dat | Stores student information |
| subjects.dat | Stores subject information |
| questions.dat | Stores examination questions |
| exams.dat | Stores examination details |
| results.dat | Stores student examination results |
| temp.dat | Temporary file for student deletion |
| temp_q.dat | Temporary file for question deletion |

## 10. Important Notes

- This is a console-based application developed in C.
- All records are stored using binary files.
- The system validates duplicate student IDs, subject codes, question IDs, and exam IDs.
- Students must have an account to access the examination portal.
- An exam requires an existing subject and at least one question.
- The examination duration is displayed, but an automatic countdown timer is not implemented.
- The application must be run from a directory where it has permission to create and modify files.

## 11. Project Contributors

This project was developed as a group project by three members.

| Member | Responsibility |
|---|---|
| Farhana Sultana(251) | Admin Management |
| Khairunnahar Parthee(140) | Examination Management |
| Nusrat Zahan(497) | Student & Result Management |

## 12. Future Improvements

- Implement an automatic examination timer.
- Add question and option shuffling.
- Introduce stronger password security.
- Develop a graphical user interface.
- Add database integration.
- Generate downloadable examination reports.

## 13. Conclusion

The Online Examination System demonstrates the practical implementation of structured programming, functions, structures, file handling, data validation, and menu-driven application development in C.

It provides a basic platform for managing students, examinations, and academic results efficiently.
