#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 50
#define DATA_FILE "student_records.bin"

// --- STRUCTURE DEFINITION ---
typedef struct {
    int rollNo;
    char name[50];
    char branch[20];
    float marks[5];
    float total;
    float percentage;
    char grade;
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;

// --- FUNCTION PROTOTYPES ---
void clearBuffer();
void calculateResult(Student *s);
void saveToFile();
void loadFromFile();
void addStudentRecord();
void displayAllRanked();
void searchByRoll();
void searchByName();
void sortByPercentage();

// --- UTILITY FUNCTIONS ---

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void calculateResult(Student *s) {
    s->total = 0;
    for (int i = 0; i < 5; i++) {
        s->total += s->marks[i];
    }
    s->percentage = s->total / 5.0;

    if (s->percentage >= 90) s->grade = 'A';      
    else if (s->percentage >= 80) s->grade = 'B'; 
    else if (s->percentage >= 70) s->grade = 'C'; 
    else if (s->percentage >= 60) s->grade = 'D'; 
    else if (s->percentage >= 50) s->grade = 'E'; 
    else s->grade = 'F';                          
}



void sortByPercentage() {
    Student temp;
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {
            if (students[j].percentage < students[j+1].percentage) {
                temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }
}

// --- FILE PERSISTENCE ---

void saveToFile() {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp) {
        fwrite(&studentCount, sizeof(int), 1, fp);
        fwrite(students, sizeof(Student), studentCount, fp);
        fclose(fp);
    }
}



void loadFromFile() {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp) {
        if (fread(&studentCount, sizeof(int), 1, fp) == 1) {
            fread(students, sizeof(Student), studentCount, fp);
        }
        fclose(fp);
    }
}

// --- CORE FUNCTIONALITIES ---

void addStudentRecord() {
    if (studentCount >= MAX_STUDENTS) {
        printf("\n[ALERT] Capacity reached!\n");
        return;
    }

    Student s;
    printf("\n--- Add New Student ---");
    printf("\nEnter Roll Number: ");
    while (scanf("%d", &s.rollNo) != 1) {
        printf("[ERROR] Numeric values only! Try again: ");
        clearBuffer();
    }
    clearBuffer();

    printf("Enter Name: ");
    fgets(s.name, 50, stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    printf("Enter Branch: ");
    fgets(s.branch, 20, stdin);
    s.branch[strcspn(s.branch, "\n")] = 0;

    for (int i = 0; i < 5; i++) {
        while (1) {
            printf("Enter Marks for Subject %d (0-100): ", i + 1);
            if (scanf("%f", &s.marks[i]) != 1) {
                printf("[ERROR] Invalid input! Numeric values only.\n");
                clearBuffer();
                continue;
            }
            if (s.marks[i] < 0 || s.marks[i] > 100) {
                printf("[ERROR] Marks must be between 0 and 100.\n");
            } else {
                break;
            }
        }
    }

    calculateResult(&s);
    students[studentCount++] = s;
    saveToFile();
    printf("\n[SUCCESS] Record for %s saved.\n", s.name);
}

void displayAllRanked() {
    if (studentCount == 0) {
        printf("\n[INFO] No records found.\n");
        return;
    }

    sortByPercentage(); 

    printf("\n%-10s %-20s %-10s %-10s %-10s %-5s", "ROLL", "NAME", "BRANCH", "TOTAL", "PERC%", "GRADE");
    printf("\n----------------------------------------------------------------------");
    for (int i = 0; i < studentCount; i++) {
        printf("\n%-10d %-20s %-10s %-10.2f %-10.2f %-5c", 
            students[i].rollNo, students[i].name, students[i].branch, 
            students[i].total, students[i].percentage, students[i].grade);
    }
    printf("\n");
}

void searchByRoll() {
    int r;
    printf("\nEnter Roll Number: ");
    scanf("%d", &r);
    
    for (int i = 0; i < studentCount; i++) {
        if (students[i].rollNo == r) {
            printf("\n--- Student Details ---\nName: %s\nTotal: %.2f\nGrade: %c\n", 
                    students[i].name, students[i].total, students[i].grade);
            return;
        }
    }
    printf("\n[ERROR] Roll Number %d not found.\n", r);
}

void searchByName() {
    char query[50];
    int found = 0;
    clearBuffer();
    printf("\nEnter Name (Partial Match): ");
    fgets(query, 50, stdin);
    query[strcspn(query, "\n")] = 0;

    for (int i = 0; i < studentCount; i++) {
        if (strstr(students[i].name, query)) {
            printf("\nFound: %s (Roll: %d) | Grade: %c", 
                    students[i].name, students[i].rollNo, students[i].grade);
            found = 1;
        }
    }
    if (!found) printf("\nNo matches found.");
}

// --- MAIN INTERFACE ---

int main() {
    int choice;
    loadFromFile(); 

    while (1) {
        printf("\n\n===== EDUTRACK EXAM SYSTEM =====");
        printf("\n1. Add Record  2. Ranked List  3. Search Roll  4. Search Name  5. Exit");
        printf("\nAction > ");
        
        if (scanf("%d", &choice) != 1) {
            clearBuffer();
            printf("Invalid input! Use numbers 1-5.");
            continue;
        }

        switch (choice) {
            case 1: addStudentRecord(); break;
            case 2: displayAllRanked(); break;
            case 3: searchByRoll(); break;
            case 4: searchByName(); break;
            case 5: 
                saveToFile();
                printf("\nExiting...\n");
                exit(0);
            default: printf("\nInvalid Choice!");
        }
        printf("\n\nPress Enter to continue...");
        clearBuffer();
        getchar();
    }
    return 0;
}
