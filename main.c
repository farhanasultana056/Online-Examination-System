#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ================= DATA STRUCTURES (UNCHANGED) ================= */
struct Student {
    char id[20];
    char name[50];
    char password[30];
};

struct Subject {
    char code[20];
    char name[50];
};

struct Question {
    int qId;
    char subjectCode[20];
    char text[256];
    char optA[100], optB[100], optC[100], optD[100];
    char correctOpt;
};

struct Exam {
    char examId[20];
    char title[50];
    char subjectCode[20];
    int durationMinutes;
};

struct Result {
    char studentId[20];
    char studentName[50];
    char examId[20];
    char examTitle[50];
    int score;
    int total;
};

/* ================= FUNCTION DECLARATIONS ================= */
void clearInput(void);
void readLine(char text[], int size);
void pauseScreen(void);
int confirmAction(void);
int studentExists(const char id[]);
int subjectExists(const char code[]);
int questionExists(int id);
int examExists(const char id[]);
int subjectHasQuestions(const char code[]);

/*Admin Management */
void adminLogin(void);
void adminMenu(void);
void addStudent(void);
void viewStudents(void);
void updateStudent(void);
void deleteStudent(void);
void manageSubjects(void);
void searchStudent(void);
void countStudents(void);

/* Examination Management */
void examManagementMenu(void);
void addQuestion(void);
void viewQuestions(void);
void updateQuestion(void);
void deleteQuestion(void);
void createExam(void);
void viewAvailableExams(void);
void searchQuestion(void);
void searchExam(void);
void countSubjectQuestions(void);

/* Student and Result Management */
void studentPortalMenu(void);
void studentRegistration(void);
void studentLogin(void);
void studentDashboard(struct Student student);
void viewStudentProfile(struct Student student);
void changeStudentPassword(struct Student *student);
void startExamination(struct Student student);
void viewPreviousResults(char studentId[]);
void studentResultSummary(char studentId[]);

/* ================= MAIN FUNCTION ================= */
int main(void) {
    int choice;

    while (1) {
        printf("\n====================================\n");
        printf("      ONLINE EXAMINATION SYSTEM\n");
        printf("====================================\n");
        printf("1. Admin Management\n");
        printf("2. Examination Management\n");
        printf("3. Student & Result Portal\n");
        printf("0. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid input! Enter a number.\n");
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                adminLogin();
                break;
            case 2:
                examManagementMenu();
                break;
            case 3:
                studentPortalMenu();
                break;
            case 0:
                printf("Thank you for using the system!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
                pauseScreen();
        }
    }
}

/* ================= COMMON FUNCTIONS ================= */
void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

void readLine(char text[], int size) {
    if (fgets(text, size, stdin) != NULL)
        text[strcspn(text, "\n")] = '\0';
    else
        text[0] = '\0';
}

void pauseScreen(void) {
    printf("\nPress Enter to continue...");
    getchar();
}

int confirmAction(void) {
    char choice;
    printf("Are you sure? (Y/N): ");
    scanf(" %c", &choice);
    clearInput();
    return toupper((unsigned char)choice) == 'Y';
}

/* ================= DUPLICATE / VALIDATION HELPERS ================= */
int studentExists(const char id[]) {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;
    if (!fp) {
        return 0;
    }
    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (strcmp(s.id, id) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int subjectExists(const char code[]) {
    FILE *fp = fopen("subjects.dat", "rb");
    struct Subject sub;
    if (!fp) {
        return 0;
    }
    while (fread(&sub, sizeof(sub), 1, fp) == 1) {
        if (strcmp(sub.code, code) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int questionExists(int id) {
    FILE *fp = fopen("questions.dat", "rb");
    struct Question q;
    if (!fp) {
        return 0;
    }
    while (fread(&q, sizeof(q), 1, fp) == 1) {
        if (q.qId == id) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int examExists(const char id[]) {
    FILE *fp = fopen("exams.dat", "rb");
    struct Exam ex;
    if (!fp) {
        return 0;
    }
    while (fread(&ex, sizeof(ex), 1, fp) == 1) {
        if (strcmp(ex.examId, id) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int subjectHasQuestions(const char code[]) {
    FILE *fp = fopen("questions.dat", "rb");
    struct Question q;
    if (!fp) {
        return 0;
    }
    while (fread(&q, sizeof(q), 1, fp) == 1) {
        if (strcmp(q.subjectCode, code) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

/* ======================================================
               ADMIN MANAGEMENT
   ====================================================== */
void adminLogin(void) {
    char username[30], password[30];

    printf("\n--- ADMIN LOGIN ---\nUsername: ");
    scanf("%29s", username);
    printf("Password: ");
    scanf("%29s", password);
    clearInput();

    if (strcmp(username, "admin") == 0 && strcmp(password, "1234") == 0) {
        printf("Admin login successful!\n");
        pauseScreen();
        adminMenu();
    } else {
        printf("Invalid username or password!\n");
        pauseScreen();
    }
}

void adminMenu(void) {
    int choice;
    while (1) {
        printf("\n========== ADMIN MENU ==========\n");
        printf("1. Add Student\n2. View Students\n3. Update Student\n");
        printf("4. Delete Student\n5. Manage Subjects\n");
        printf("6. Search Student by ID\n7. Count Students\n0. Logout\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid input!\n");
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                updateStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                manageSubjects();
                break;
            case 6:
                searchStudent();
                break;
            case 7:
                countStudents();
                break;
            case 0:
                return;
            default: printf("Invalid choice!\n"); pauseScreen();
        }
    }
}

void addStudent(void) {
    FILE *fp;
    struct Student s;

    printf("\n--- ADD STUDENT ---\nStudent ID: ");
    scanf("%19s", s.id);
    clearInput();

    if (studentExists(s.id)) {
        printf("This Student ID already exists!\n");
        pauseScreen();
        return;
    }

    printf("Student Name: ");
    readLine(s.name, sizeof(s.name));
    printf("Password: ");
    scanf("%29s", s.password);
    clearInput();

    fp = fopen("students.dat", "ab");
    if (!fp) {
        printf("Cannot open student file!\n");
        pauseScreen();
        return;
    }
    fwrite(&s, sizeof(s), 1, fp);
    fclose(fp);
    printf("Student added successfully!\n");
    pauseScreen();
}

void viewStudents(void) {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;
    int count = 0;

    if (!fp) {
        printf("No student records found.\n");
        pauseScreen();
        return;
    }
    printf("\n--- STUDENT LIST ---\n");
    while (fread(&s, sizeof(s), 1, fp) == 1) {
        printf("ID: %-15s Name: %s\n", s.id, s.name);
        count++;
    }
    printf("Total students: %d\n", count);
    fclose(fp);
    pauseScreen();
}

void updateStudent(void) {
    FILE *fp = fopen("students.dat", "rb+");
    struct Student s;
    char id[20];
    int found = 0;

    if (!fp) {
        printf("No student records found.\n");
        pauseScreen();
        return;
    }
    printf("Enter Student ID to update: ");
    scanf("%19s", id);
    clearInput();

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (strcmp(s.id, id) == 0) {
            found = 1;
            printf("New name: ");
            readLine(s.name, sizeof(s.name));
            printf("New password: ");
            scanf("%29s", s.password);
            clearInput();
            fseek(fp, -(long)sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            break;
        }
    }
    fclose(fp);
    printf(found ? "Student updated successfully!\n" : "Student ID not found!\n");
    pauseScreen();
}

void deleteStudent(void) {
    FILE *fp = fopen("students.dat", "rb");
    FILE *temp;
    struct Student s;
    char id[20];
    int found = 0;

    if (!fp) {
        printf("No student records found.\n");
        pauseScreen();
        return;
    }
    printf("Enter Student ID to delete: ");
    scanf("%19s", id);
    clearInput();

    if (!confirmAction()) {
        printf("Delete cancelled.\n");
        fclose(fp);
        pauseScreen();
        return;
    }

    temp = fopen("temp.dat", "wb");
    if (!temp) {
        fclose(fp);
        printf("Cannot create temporary file!\n");
        pauseScreen();
        return;
    }
    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (strcmp(s.id, id) == 0) {
            found = 1;
        }
        else fwrite(&s, sizeof(s), 1, temp);
    }
    fclose(fp);
    fclose(temp);

    if (found) {
        remove("students.dat");
        rename("temp.dat", "students.dat");
        printf("Student deleted successfully!\n");
    } else {
        remove("temp.dat");
        printf("Student ID not found!\n");
    }
    pauseScreen();
}

void manageSubjects(void) {
    FILE *fp;
    struct Subject sub;
    int choice;

    printf("\n--- MANAGE SUBJECTS ---\n1. Add Subject\n2. View Subjects\nChoice: ");
    if (scanf("%d", &choice) != 1) {
        clearInput();
        printf("Invalid input!\n");
        pauseScreen();
        return;
    }
    clearInput();

    if (choice == 1) {
        printf("Subject Code: ");
        scanf("%19s", sub.code);
        clearInput();
        if (subjectExists(sub.code)) {
            printf("Subject code already exists!\n");
            pauseScreen();
            return;
        }
        printf("Subject Name: ");
        readLine(sub.name, sizeof(sub.name));
        fp = fopen("subjects.dat", "ab");
        if (!fp) {
            printf("Cannot open subject file!\n");
            pauseScreen();
            return;
        }
        fwrite(&sub, sizeof(sub), 1, fp);
        fclose(fp);
        printf("Subject added successfully!\n");
    } else if (choice == 2) {
        fp = fopen("subjects.dat", "rb");
        if (!fp) printf("No subjects found.\n");
        else {
            while (fread(&sub, sizeof(sub), 1, fp) == 1)
                printf("%s - %s\n", sub.code, sub.name);
            fclose(fp);
        }
    } else printf("Invalid choice!\n");
    pauseScreen();
}

void searchStudent(void) {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;
    char id[20];
    int found = 0;

    if (!fp) {
        printf("No student records found.\n");
        pauseScreen();
        return;
    }
    printf("Enter Student ID to search: ");
    scanf("%19s", id);
    clearInput();

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (strcmp(s.id, id) == 0) {
            printf("Student found!\nID: %s\nName: %s\n", s.id, s.name);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("Student not found.\n");
    pauseScreen();
}

void countStudents(void) {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;
    int count = 0;
    if (fp) {
        while (fread(&s, sizeof(s), 1, fp) == 1) count++;
        fclose(fp);
    }
    printf("Total registered students: %d\n", count);
    pauseScreen();
}
/* ======================================================
              EXAMINATION MANAGEMENT
   ====================================================== */
void examManagementMenu(void) {
    int choice;
    while (1) {
        printf("\n====== EXAMINATION MANAGEMENT ======\n");
        printf("1. Add Question\n2. View Questions\n3. Update Question\n");
        printf("4. Delete Question\n5. Create Exam\n6. View Available Exams\n");
        printf("7. Search Question by ID\n8. Search Exam by ID\n");
        printf("9. Count Questions by Subject\n0. Back\nChoice: ");

        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid input!\n");
            continue;
        }
        clearInput();

        switch (choice) {
            case 1:
                addQuestion();
                break;
            case 2:
                viewQuestions();
                break;
            case 3:
                updateQuestion();
                break;
            case 4:
                deleteQuestion();
                break;
            case 5:
                createExam();
                break;
            case 6:
                viewAvailableExams();
                break;
            case 7:
                searchQuestion();
                break;
            case 8:
                searchExam();
                break;
            case 9:
                countSubjectQuestions();
                break;
            case 0:
                return;
            default: printf("Invalid choice!\n"); pauseScreen();
        }
    }
}

void addQuestion(void) {
    FILE *fp;
    struct Question q;

    printf("\n--- ADD QUESTION ---\nQuestion ID: ");
    if (scanf("%d", &q.qId) != 1) {
        clearInput();
        printf("Invalid ID!\n");
        pauseScreen();
        return;
    }
    if (questionExists(q.qId)) {
        clearInput();
        printf("Question ID already exists!\n");
        pauseScreen();
        return;
    }
    printf("Subject Code: ");
    scanf("%19s", q.subjectCode);
    clearInput();
    if (!subjectExists(q.subjectCode)) {
        printf("Subject code does not exist. Add the subject first.\n");
        pauseScreen();
        return;
    }

    printf("Question: "); readLine(q.text, sizeof(q.text));
    printf("Option A: "); readLine(q.optA, sizeof(q.optA));
    printf("Option B: "); readLine(q.optB, sizeof(q.optB));
    printf("Option C: "); readLine(q.optC, sizeof(q.optC));
    printf("Option D: "); readLine(q.optD, sizeof(q.optD));
    do {
        printf("Correct Option (A/B/C/D): ");
        scanf(" %c", &q.correctOpt);
        clearInput();
        q.correctOpt = (char)toupper((unsigned char)q.correctOpt);
        if (q.correctOpt < 'A' || q.correctOpt > 'D')
            printf("Please enter only A, B, C or D.\n");
    } while (q.correctOpt < 'A' || q.correctOpt > 'D');

    fp = fopen("questions.dat", "ab");
    if (!fp) {
        printf("Cannot open question file!\n");
        pauseScreen();
        return;
    }
    fwrite(&q, sizeof(q), 1, fp);
    fclose(fp);
    printf("Question added successfully!\n");
    pauseScreen();
}

void viewQuestions(void) {
    FILE *fp = fopen("questions.dat", "rb");
    struct Question q;
    if (!fp) {
        printf("No questions found.\n");
        pauseScreen();
        return;
    }
    printf("\n--- QUESTION BANK ---\n");
    while (fread(&q, sizeof(q), 1, fp) == 1) {
        printf("\nID: %d | Subject: %s\n%s\nA. %s\nB. %s\nC. %s\nD. %s\n",
               q.qId, q.subjectCode, q.text, q.optA, q.optB, q.optC, q.optD);
        printf("Correct answer: %c\n", q.correctOpt);
    }
    fclose(fp);
    pauseScreen();
}

void updateQuestion(void) {
    FILE *fp = fopen("questions.dat", "rb+");
    struct Question q;
    int id, found = 0;

    if (!fp) {
        printf("No questions found.\n");
        pauseScreen();
        return;
    }
    printf("Question ID to update: ");
    if (scanf("%d", &id) != 1) {
        clearInput();
        fclose(fp);
        printf("Invalid ID!\n");
        pauseScreen();
        return;
    }
    clearInput();

    while (fread(&q, sizeof(q), 1, fp) == 1) {
        if (q.qId == id) {
            found = 1;
            printf("New question: "); readLine(q.text, sizeof(q.text));
            printf("New Option A: "); readLine(q.optA, sizeof(q.optA));
            printf("New Option B: "); readLine(q.optB, sizeof(q.optB));
            printf("New Option C: "); readLine(q.optC, sizeof(q.optC));
            printf("New Option D: "); readLine(q.optD, sizeof(q.optD));
            do {
                printf("New correct option (A/B/C/D): ");
                scanf(" %c", &q.correctOpt);
                clearInput();
                q.correctOpt = (char)toupper((unsigned char)q.correctOpt);
            } while (q.correctOpt < 'A' || q.correctOpt > 'D');
            fseek(fp, -(long)sizeof(q), SEEK_CUR);
            fwrite(&q, sizeof(q), 1, fp);
            break;
        }
    }
    fclose(fp);
    printf(found ? "Question updated successfully!\n" : "Question ID not found!\n");
    pauseScreen();
}

void deleteQuestion(void) {
    FILE *fp = fopen("questions.dat", "rb");
    FILE *temp;
    struct Question q;
    int id, found = 0;

    if (!fp) {
        printf("No questions found.\n");
        pauseScreen();
        return;
    }
    printf("Question ID to delete: ");
    if (scanf("%d", &id) != 1) {
        clearInput();
        fclose(fp);
        printf("Invalid ID!\n");
        pauseScreen();
        return;
    }
    clearInput();
    if (!confirmAction()) {
        fclose(fp);
        printf("Delete cancelled.\n");
        pauseScreen();
        return;
    }
    temp = fopen("temp_q.dat", "wb");
    if (!temp) {
        fclose(fp);
        printf("Cannot create temporary file!\n");
        pauseScreen();
        return;
    }
    while (fread(&q, sizeof(q), 1, fp) == 1) {
        if (q.qId == id) {
            found = 1;
        }
        else fwrite(&q, sizeof(q), 1, temp);
    }
    fclose(fp);
    fclose(temp);
    if (found) {
        remove("questions.dat");
        rename("temp_q.dat", "questions.dat");
        printf("Question deleted successfully!\n");
    } else {
        remove("temp_q.dat");
        printf("Question ID not found!\n");
    }
    pauseScreen();
}

void createExam(void) {
    FILE *fp;
    struct Exam ex;

    printf("\n--- CREATE EXAM ---\nExam ID: ");
    scanf("%19s", ex.examId);
    clearInput();
    if (examExists(ex.examId)) {
        printf("Exam ID already exists!\n");
        pauseScreen();
        return;
    }
    printf("Exam Title: ");
    readLine(ex.title, sizeof(ex.title));
    printf("Subject Code: ");
    scanf("%19s", ex.subjectCode);
    clearInput();
    if (!subjectExists(ex.subjectCode)) {
        printf("Subject code does not exist. Add the subject first.\n");
        pauseScreen();
        return;
    }
    if (!subjectHasQuestions(ex.subjectCode)) {
        printf("No questions exist for this subject. Add questions first.\n");
        pauseScreen();
        return;
    }
    do {
        printf("Duration in minutes (minimum 1): ");
        if (scanf("%d", &ex.durationMinutes) != 1) {
            clearInput();
            ex.durationMinutes = 0;
        } else clearInput();
        if (ex.durationMinutes < 1) printf("Invalid duration!\n");
    } while (ex.durationMinutes < 1);

    fp = fopen("exams.dat", "ab");
    if (!fp) {
        printf("Cannot open exam file!\n");
        pauseScreen();
        return;
    }
    fwrite(&ex, sizeof(ex), 1, fp);
    fclose(fp);
    printf("Exam created successfully!\n");
    pauseScreen();
}

void viewAvailableExams(void) {
    FILE *fp = fopen("exams.dat", "rb");
    struct Exam ex;
    if (!fp) {
        printf("No exams available.\n");
        pauseScreen();
        return;
    }
    printf("\n--- AVAILABLE EXAMS ---\n");
    while (fread(&ex, sizeof(ex), 1, fp) == 1)
        printf("%s | %s | Subject: %s | %d minutes\n",
               ex.examId, ex.title, ex.subjectCode, ex.durationMinutes);
    fclose(fp);
    pauseScreen();
}

void searchQuestion(void) {
    FILE *fp = fopen("questions.dat", "rb");
    struct Question q;
    int id, found = 0;
    if (!fp) {
        printf("Question bank is empty.\n");
        pauseScreen();
        return;
    }
    printf("Question ID: ");
    if (scanf("%d", &id) != 1) {
        clearInput();
        fclose(fp);
        printf("Invalid ID!\n");
        pauseScreen();
        return;
    }
    clearInput();
    while (fread(&q, sizeof(q), 1, fp) == 1) {
        if (q.qId == id) {
            printf("ID: %d | Subject: %s\n%s\nA.%s\nB.%s\nC.%s\nD.%s\n",
                   q.qId, q.subjectCode, q.text, q.optA, q.optB, q.optC, q.optD);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("Question not found.\n");
    pauseScreen();
}

void searchExam(void) {
    FILE *fp = fopen("exams.dat", "rb");
    struct Exam ex;
    char id[20];
    int found = 0;
    if (!fp) {
        printf("No exams available.\n");
        pauseScreen();
        return;
    }
    printf("Exam ID: ");
    scanf("%19s", id);
    clearInput();
    while (fread(&ex, sizeof(ex), 1, fp) == 1) {
        if (strcmp(ex.examId, id) == 0) {
            printf("Exam: %s\nSubject: %s\nDuration: %d minutes\n",
                   ex.title, ex.subjectCode, ex.durationMinutes);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (!found) printf("Exam not found.\n");
    pauseScreen();
}

void countSubjectQuestions(void) {
    FILE *fp = fopen("questions.dat", "rb");
    struct Question q;
    char code[20];
    int count = 0;
    if (!fp) {
        printf("No questions available.\n");
        pauseScreen();
        return;
    }
    printf("Subject Code: ");
    scanf("%19s", code);
    clearInput();
    while (fread(&q, sizeof(q), 1, fp) == 1)
        if (strcmp(q.subjectCode, code) == 0) {
            count++;
        }
    fclose(fp);
    printf("Total questions for subject %s: %d\n", code, count);
    pauseScreen();
}

    /* ======================================================
                STUDENT AND RESULT MANAGEMENT
   ====================================================== */
void studentPortalMenu(void) {
    int choice;
    while (1) {
        printf("\n======= STUDENT PORTAL =======\n");
        printf("1. Student Registration\n2. Student Login\n0. Back\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid input!\n");
            continue;
        }
        clearInput();
        switch (choice) {
            case 1:
                studentRegistration();
                break;
            case 2:
                studentLogin();
                break;
            case 0:
                return;
            default: printf("Invalid choice!\n"); pauseScreen();
        }
    }
}

void studentRegistration(void) {
    printf("\n--- STUDENT REGISTRATION ---\n");
    addStudent();
}

void studentLogin(void) {
    FILE *fp = fopen("students.dat", "rb");
    struct Student s;
    char id[20], password[30];
    int found = 0;

    if (!fp) {
        printf("No registered students. Register first.\n");
        pauseScreen();
        return;
    }
    printf("\n--- STUDENT LOGIN ---\nStudent ID: ");
    scanf("%19s", id);
    printf("Password: ");
    scanf("%29s", password);
    clearInput();

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (strcmp(s.id, id) == 0 && strcmp(s.password, password) == 0) {
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (found) {
        printf("Welcome, %s!\n", s.name);
        pauseScreen();
        studentDashboard(s);
    } else {
        printf("Invalid Student ID or Password!\n");
        pauseScreen();
    }
}

void studentDashboard(struct Student student) {
    int choice;
    while (1) {
        printf("\n======= STUDENT DASHBOARD =======\nStudent: %s\n", student.name);
        printf("1. View Profile\n2. Start Examination\n3. View Previous Results\n");
        printf("4. Change Password\n5. Result Summary\n0. Logout\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            clearInput();
            printf("Invalid input!\n");
            continue;
        }
        clearInput();
        switch (choice) {
            case 1:
                viewStudentProfile(student);
                break;
            case 2:
                startExamination(student);
                break;
            case 3:
                viewPreviousResults(student.id);
                break;
            case 4:
                changeStudentPassword(&student);
                break;
            case 5:
                studentResultSummary(student.id);
                break;
            case 0:
                return;
            default: printf("Invalid choice!\n"); pauseScreen();
        }
    }
}

void viewStudentProfile(struct Student student) {
    printf("\n--- STUDENT PROFILE ---\n");
    printf("Student ID: %s\nStudent Name: %s\nAccount: Registered Student\n",
           student.id, student.name);
    pauseScreen();
}

void changeStudentPassword(struct Student *student) {
    FILE *fp = fopen("students.dat", "rb+");
    struct Student s;
    char oldPass[30], newPass[30];
    int found = 0;

    if (!fp) {
        printf("Student file unavailable.\n");
        pauseScreen();
        return;
    }
    printf("Current password: ");
    scanf("%29s", oldPass);
    clearInput();
    if (strcmp(oldPass, student->password) != 0) {
        printf("Current password is incorrect.\n");
        fclose(fp);
        pauseScreen();
        return;
    }
    printf("New password: ");
    scanf("%29s", newPass);
    clearInput();
    if (strlen(newPass) < 4) {
        printf("Password must contain at least 4 characters.\n");
        fclose(fp);
        pauseScreen();
        return;
    }

    while (fread(&s, sizeof(s), 1, fp) == 1) {
        if (strcmp(s.id, student->id) == 0) {
            strcpy(s.password, newPass);
            fseek(fp, -(long)sizeof(s), SEEK_CUR);
            fwrite(&s, sizeof(s), 1, fp);
            strcpy(student->password, newPass);
            found = 1;
            break;
        }
    }
    fclose(fp);
    if (found) printf("Password changed. Please log in again next time.\n");
    else printf("Student record not found.\n");
    pauseScreen();
}

void startExamination(struct Student student) {
    FILE *examFile = fopen("exams.dat", "rb");
    FILE *questionFile;
    FILE *resultFile;
    struct Exam ex;
    struct Question q;
    struct Result result;
    char examId[20], answer;
    int examFound = 0;

    if (!examFile) {
        printf("No exams available.\n");
        pauseScreen();
        return;
    }
    printf("\n--- AVAILABLE EXAMS ---\n");
    while (fread(&ex, sizeof(ex), 1, examFile) == 1)
        printf("%s - %s (Subject: %s, Time: %d minutes)\n",
               ex.examId, ex.title, ex.subjectCode, ex.durationMinutes);

    rewind(examFile);
    printf("Enter Exam ID: ");
    scanf("%19s", examId);
    clearInput();
    while (fread(&ex, sizeof(ex), 1, examFile) == 1) {
        if (strcmp(ex.examId, examId) == 0) {
            examFound = 1;
            break;
        }
    }
    fclose(examFile);
    if (!examFound) {
        printf("Invalid Exam ID!\n");
        pauseScreen();
        return;
    }

    questionFile = fopen("questions.dat", "rb");
    if (!questionFile) {
        printf("No questions available.\n");
        pauseScreen();
        return;
    }

    strcpy(result.studentId, student.id);
    strcpy(result.studentName, student.name);
    strcpy(result.examId, ex.examId);
    strcpy(result.examTitle, ex.title);
    result.score = 0;
    result.total = 0;

    printf("\n======= EXAM: %s =======\n", ex.title);
    printf("Note: Duration is displayed; automatic timer is not implemented in this console version.\n");
    while (fread(&q, sizeof(q), 1, questionFile) == 1) {
        if (strcmp(q.subjectCode, ex.subjectCode) == 0) {
            result.total++;
            printf("\nQuestion %d of exam\n%s\nA. %s\nB. %s\nC. %s\nD. %s\n",
                   result.total, q.text, q.optA, q.optB, q.optC, q.optD);
            printf("Your answer (A/B/C/D, or X to skip): ");
            scanf(" %c", &answer);
            clearInput();
            answer = (char)toupper((unsigned char)answer);
            if (answer == q.correctOpt) result.score++;
        }
    }
    fclose(questionFile);

    if (result.total == 0) {
        printf("No questions found for this subject.\n");
        pauseScreen();
        return;
    }
    resultFile = fopen("results.dat", "ab");
    if (!resultFile) {
        printf("Cannot save result!\n");
        pauseScreen();
        return;
    }
    fwrite(&result, sizeof(result), 1, resultFile);
    fclose(resultFile);

    printf("\n======= EXAM RESULT =======\nStudent: %s\nExam: %s\n",
           result.studentName, result.examTitle);
    printf("Score: %d out of %d\nPercentage: %.2f%%\n",
           result.score, result.total,
           (result.score * 100.0) / result.total);
    if (result.score * 2 >= result.total) printf("Status: PASSED\n");
    else printf("Status: FAILED\n");
    pauseScreen();
}

void viewPreviousResults(char studentId[]) {
    FILE *fp = fopen("results.dat", "rb");
    struct Result result;
    int found = 0;

    if (!fp) {
        printf("No previous results found.\n");
        pauseScreen();
        return;
    }
    printf("\n======= PREVIOUS RESULTS =======\n");
    while (fread(&result, sizeof(result), 1, fp) == 1) {
        if (strcmp(result.studentId, studentId) == 0) {
            found = 1;
            printf("Exam ID: %s\nExam Title: %s\nScore: %d / %d\n",
                   result.examId, result.examTitle, result.score, result.total);
            if (result.total > 0)
                printf("Percentage: %.2f%%\n",
                       result.score * 100.0 / result.total);
            printf("Status: %s\n-------------------------\n",
                   result.score * 2 >= result.total ? "PASSED" : "FAILED");
        }
    }
    fclose(fp);
    if (!found) printf("You have not participated in any exam yet.\n");
    pauseScreen();
}

void studentResultSummary(char studentId[]) {
    FILE *fp = fopen("results.dat", "rb");
    struct Result r;
    int exams = 0, totalScore = 0, totalMarks = 0, best = -1;
    char bestTitle[50] = "N/A";

    if (!fp) {
        printf("No results found.\n");
        pauseScreen();
        return;
    }
    while (fread(&r, sizeof(r), 1, fp) == 1) {
        if (strcmp(r.studentId, studentId) == 0) {
            exams++;
            totalScore += r.score;
            totalMarks += r.total;
            if (r.total > 0 && (best == -1 ||
                r.score * 100.0 / r.total > best)) {
                best = (int)(r.score * 100.0 / r.total);
                strcpy(bestTitle, r.examTitle);
            }
        }
    }
    fclose(fp);

    printf("\n======= RESULT SUMMARY =======\n");
    printf("Exams participated: %d\n", exams);
    if (totalMarks > 0)
        printf("Overall percentage: %.2f%%\n",
               totalScore * 100.0 / totalMarks);
    else
        printf("Overall percentage: N/A\n");
    printf("Best exam: %s (%d%%)\n", bestTitle, best < 0 ? 0 : best);
    pauseScreen();
}
 
