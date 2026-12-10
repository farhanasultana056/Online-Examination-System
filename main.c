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
void changeStudentPassword(struct Student student);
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
   MEMBER 1: ADMIN MANAGEMENT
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
