#include <stdio.h>
#include <string.h>

#define MAX 100          // Maximum number of students
#define SUBJECTS 5       // Number of subjects

// Structure to store student data
struct Student {
    int roll;                   // Roll number
    char name[50];              // Student name
    float marks[SUBJECTS];      // Marks in subjects
    float percentage;           // Percentage
    char grade;                 // Grade (A/B/C/F)
};

// Global array to store students
struct Student s[MAX];
int count = 0;   // Number of students

// Function to calculate percentage and grade
void calculateResult(struct Student *st) {
    float total = 0;

    // Add all subject marks
    for (int i = 0; i < SUBJECTS; i++) {
        total += st->marks[i];
    }

    // Calculate percentage
    st->percentage = total / SUBJECTS;

    // Assign grade based on percentage
    if (st->percentage >= 80)
        st->grade = 'A';
    else if (st->percentage >= 60)
        st->grade = 'B';
    else if (st->percentage >= 40)
        st->grade = 'C';
    else
        st->grade = 'F';
}

// Function to add a new student
void addStudent() {
    printf("\nEnter Roll Number: ");
    scanf("%d", &s[count].roll);

    printf("Enter Name: ");
    scanf(" %[^\n]", s[count].name);   // Read full name with spaces

    printf("Enter marks of %d subjects:\n", SUBJECTS);

    // Input marks
    for (int i = 0; i < SUBJECTS; i++) {
        printf("Subject %d: ", i + 1);
        scanf("%f", &s[count].marks[i]);
    }

    // Calculate result
    calculateResult(&s[count]);

    count++;  // Increase student count

    printf("Student added successfully!\n");
}

// Function to display all students
void displayStudents() {
    if (count == 0) {
        printf("\nNo records found.\n");
        return;
    }

    printf("\n--- Student Records ---\n");

    for (int i = 0; i < count; i++) {
        printf("\nRoll: %d", s[i].roll);
        printf("\nName: %s", s[i].name);

        printf("\nMarks: ");
        for (int j = 0; j < SUBJECTS; j++) {
            printf("%.1f ", s[i].marks[j]);
        }

        printf("\nPercentage: %.2f", s[i].percentage);
        printf("\nGrade: %c\n", s[i].grade);

        // Weak subject detection (marks < 40)
        for (int j = 0; j < SUBJECTS; j++) {
            if (s[i].marks[j] < 40) {
                printf("-> Needs improvement in Subject %d\n", j + 1);
            }
        }
    }
}

// Function to search student by roll number
void searchStudent() {
    int roll, found = 0;

    printf("\nEnter roll number: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++) {
        if (s[i].roll == roll) {
            printf("\nStudent Found!\n");
            printf("Name: %s\n", s[i].name);
            printf("Percentage: %.2f\n", s[i].percentage);
            printf("Grade: %c\n", s[i].grade);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Student not found.\n");
}

// Function to sort students (Ranking using Bubble Sort)
void sortStudents() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {

            // Compare percentages
            if (s[j].percentage < s[j + 1].percentage) {

                // Swap students
                struct Student temp = s[j];
                s[j] = s[j + 1];
                s[j + 1] = temp;
            }
        }
    }

    printf("Students ranked successfully!\n");
}

// Function to display overall topper
void showTopper() {
    if (count == 0) return;

    sortStudents();  // Ensure sorted

    printf("\n🏆 Topper:\n");
    printf("Name: %s\n", s[0].name);
    printf("Percentage: %.2f\n", s[0].percentage);
}

// Function to find subject-wise toppers
void subjectTopper() {
    for (int sub = 0; sub < SUBJECTS; sub++) {

        int topIndex = 0;

        for (int i = 1; i < count; i++) {
            if (s[i].marks[sub] > s[topIndex].marks[sub]) {
                topIndex = i;
            }
        }

        printf("\nSubject %d Topper: %s (%.2f marks)\n",
               sub + 1, s[topIndex].name, s[topIndex].marks[sub]);
    }
}

// Function to display class statistics
void classStats() {
    if (count == 0) return;

    float total = 0;
    int pass = 0, fail = 0;

    for (int i = 0; i < count; i++) {
        total += s[i].percentage;

        if (s[i].grade == 'F')
            fail++;
        else
            pass++;
    }

    printf("\nClass Average: %.2f\n", total / count);
    printf("Pass: %d | Fail: %d\n", pass, fail);
}

// Function to print result card
void resultCard() {
    int roll;
    printf("\nEnter roll: ");
    scanf("%d", &roll);

    for (int i = 0; i < count; i++) {
        if (s[i].roll == roll) {

            printf("\n===== RESULT CARD =====\n");
            printf("Name: %s\n", s[i].name);
            printf("Roll: %d\n", s[i].roll);

            for (int j = 0; j < SUBJECTS; j++) {
                printf("Subject %d: %.2f\n", j + 1, s[i].marks[j]);
            }

            printf("Percentage: %.2f\n", s[i].percentage);
            printf("Grade: %c\n", s[i].grade);
            printf("=======================\n");
            return;
        }
    }

    printf("Student not found.\n");
}

// Function to save data to file
void saveToFile() {
    FILE *fp = fopen("students.dat", "wb");

    if (!fp) {
        printf("File error!\n");
        return;
    }

    // Write number of students
    fwrite(&count, sizeof(int), 1, fp);

    // Write student data
    fwrite(s, sizeof(struct Student), count, fp);

    fclose(fp);
    printf("Data saved successfully!\n");
}

// Function to load data from file
void loadFromFile() {
    FILE *fp = fopen("students.dat", "rb");

    if (!fp) return;

    fread(&count, sizeof(int), 1, fp);
    fread(s, sizeof(struct Student), count, fp);

    fclose(fp);
}

// Main function (entry point)
int main() {
    int choice;

    loadFromFile();   // Load existing data at start

    do {
        printf("\n\n--- MENU ---\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Rank Students\n");
        printf("5. Show Topper\n");
        printf("6. Subject Topper\n");
        printf("7. Class Statistics\n");
        printf("8. Result Card\n");
        printf("9. Save Data\n");
        printf("10. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: sortStudents(); break;
            case 5: showTopper(); break;
            case 6: subjectTopper(); break;
            case 7: classStats(); break;
            case 8: resultCard(); break;
            case 9: saveToFile(); break;
            case 10: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }

    } while (choice != 10);

    return 0;
}