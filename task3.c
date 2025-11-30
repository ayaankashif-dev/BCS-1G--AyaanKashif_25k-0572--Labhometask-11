#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 100

typedef struct {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    int joinYear;
    char phone[20];
    char email[50];
    int experience;
} Employee;

int currentYear() {
    time_t t;
    struct tm *tm;
    time(&t);
    tm = localtime(&t);
    return tm->tm_year + 1900;
}

void calcExperience(Employee *e) {
    e->experience = currentYear() - e->joinYear;
}

int main() {
    Employee e[MAX];
    int n;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nEmployee %d\n", i + 1);

        printf("ID: ");
        scanf("%d", &e[i].id);

        printf("Name: ");
        scanf(" %[^\n]", e[i].name);

        printf("Department (IT/HR/Finance/Marketing/Operations): ");
        scanf("%s", e[i].department);

        printf("Designation (Intern/Junior/Senior/Manager/Director): ");
        scanf("%s", e[i].designation);

        printf("Salary: ");
        scanf("%f", &e[i].salary);

        printf("Joining Year: ");
        scanf("%d", &e[i].joinYear);

        printf("Phone: ");
        scanf("%s", e[i].phone);

        printf("Email: ");
        scanf("%s", e[i].email);

        calcExperience(&e[i]);
    }

    float it=0, hr=0, fin=0, mrk=0, ops=0;
    int itc=0, hrc=0, finc=0, mrkc=0, opsc=0;

    for (int i = 0; i < n; i++) {
        if (strcmp(e[i].department, "IT") == 0) {
            it += e[i].salary; itc++;
        } else if (strcmp(e[i].department, "HR") == 0) {
            hr += e[i].salary; hrc++;
        } else if (strcmp(e[i].department, "Finance") == 0) {
            fin += e[i].salary; finc++;
        } else if (strcmp(e[i].department, "Marketing") == 0) {
            mrk += e[i].salary; mrkc++;
        } else if (strcmp(e[i].department, "Operations") == 0) {
            ops += e[i].salary; opsc++;
        }
    }

    printf("\n--- Department Salary Stats ---\n");
    if (itc) printf("IT Avg Salary: %.2f\n", it/itc);
    if (hrc) printf("HR Avg Salary: %.2f\n", hr/hrc);
    if (finc) printf("Finance Avg Salary: %.2f\n", fin/finc);
    if (mrkc) printf("Marketing Avg Salary: %.2f\n", mrk/mrkc);
    if (opsc) printf("Operations Avg Salary: %.2f\n", ops/opsc);

    printf("\nAnnual Appraisal (5-15%% Increment)\n");
    for (int i = 0; i < n; i++) {
        float inc;
        if (e[i].experience >= 10) inc = 0.15;
        else if (e[i].experience >= 5) inc = 0.10;
        else inc = 0.05;
        e[i].salary += e[i].salary * inc;
    }

    int choice;
    printf("\nSearch Employees\n1. By Department\n2. By Designation\n3. By Experience\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        char d[20];
        printf("Enter department: ");
        scanf("%s", d);
        for (int i = 0; i < n; i++)
            if (strcmp(e[i].department, d) == 0)
                printf("%s (%s) - Exp %d years\n", e[i].name, e[i].designation, e[i].experience);
    }

    if (choice == 2) {
        char d[20];
        printf("Enter designation: ");
        scanf("%s", d);
        for (int i = 0; i < n; i++)
            if (strcmp(e[i].designation, d) == 0)
                printf("%s (%s Dept)\n", e[i].name, e[i].department);
    }

    if (choice == 3) {
        int exp;
        printf("Enter minimum experience: ");
        scanf("%d", &exp);
        for (int i = 0; i < n; i++)
            if (e[i].experience >= exp)
                printf("%s - %d years\n", e[i].name, e[i].experience);
    }

    printf("\nEmployees Eligible for Promotion (>3 years in role)\n");
    for (int i = 0; i < n; i++) {
        if (e[i].experience > 3) {
            printf("%s (%s) - %d years\n", e[i].name, e[i].designation, e[i].experience);
        }
    }

    return 0;
}