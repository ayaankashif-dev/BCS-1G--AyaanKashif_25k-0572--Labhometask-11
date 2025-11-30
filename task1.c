#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    char name[50];
    int roll;
    float marks[3];
    float percentage;
    char grade[3];
} Student;

float calcPercentage(float m1, float m2, float m3) {
    return (m1 + m2 + m3) / 3.0;
}

void calcGrade(float p, char grade[]) {
    if (p >= 90) strcpy(grade, "A+");
    else if (p >= 80) strcpy(grade, "A");
    else if (p >= 70) strcpy(grade, "B+");
    else if (p >= 60) strcpy(grade, "B");
    else if (p >= 50) strcpy(grade, "C");
    else strcpy(grade, "F");
}

float inputMarks() {
    float m;
    do {
        scanf("%f", &m);
        if (m < 0 || m > 100)
            printf("Enter valid marks (0-100): ");
    } while (m < 0 || m > 100);
    return m;
}

void sortByPercentage(Student s[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (s[i].percentage < s[j].percentage) {
                Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
}

int main() {
    Student s[MAX];
    int n;

    printf("Enter number of students: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nStudent %d\n", i + 1);

        printf("Enter name: ");
        scanf(" %[^\n]", s[i].name);

        printf("Enter roll number: ");
        scanf("%d", &s[i].roll);

        printf("Enter marks in 3 subjects:\n");
        for (int j = 0; j < 3; j++) {
            printf("Subject %d: ", j + 1);
            s[i].marks[j] = inputMarks();
        }

        s[i].percentage = calcPercentage(s[i].marks[0], s[i].marks[1], s[i].marks[2]);
        calcGrade(s[i].percentage, s[i].grade);
    }

    float classAvg = 0;
    for (int i = 0; i < n; i++)
        classAvg += s[i].percentage;
    classAvg /= n;

    printf("\nClass Average: %.2f%%\n", classAvg);

    sortByPercentage(s, n);

    printf("\n--- Student Ranking ---\n");
    for (int i = 0; i < n; i++) {
        printf("%d) %s (Roll %d) - %.2f%% Grade: %s\n",
               i + 1, s[i].name, s[i].roll, s[i].percentage, s[i].grade);
    }

    int choice;
    printf("\nSearch Student:\n1. By Roll Number\n2. By Name\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int roll;
        printf("Enter roll number: ");
        scanf("%d", &roll);

        for (int i = 0; i < n; i++) {
            if (s[i].roll == roll) {
                printf("Found: %s - %.2f%% (%s)\n",
                       s[i].name, s[i].percentage, s[i].grade);
            }
        }
    }

    if (choice == 2) {
        char name[50];
        printf("Enter name: ");
        scanf(" %[^\n]", name);

        for (int i = 0; i < n; i++) {
            if (strcmp(s[i].name, name) == 0) {
                printf("Found: Roll %d - %.2f%% (%s)\n",
                       s[i].roll, s[i].percentage, s[i].grade);
            }
        }
    }

    char g[3];
    printf("\nEnter grade to search: ");
    scanf("%s", g);

    printf("\nStudents with grade %s:\n", g);
    for (int i = 0; i < n; i++) {
        if (strcmp(s[i].grade, g) == 0) {
            printf("%s (Roll %d) - %.2f%%\n",
                   s[i].name, s[i].roll, s[i].percentage);
        }
    }

    printf("\nStudents above average:\n");
    for (int i = 0; i < n; i++)
        if (s[i].percentage > classAvg)
            printf("%s - %.2f%%\n", s[i].name, s[i].percentage);

    printf("\nStudents below average:\n");
    for (int i = 0; i < n; i++)
        if (s[i].percentage < classAvg)
            printf("%s - %.2f%%\n", s[i].name, s[i].percentage);

    return 0;
}