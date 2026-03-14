// UNIVERSITY MANAGEMENT SYSTEM
// Author: Dil Jan Khan and Wasat Ullah
// Features: Student Management, Attendance, Grades, Teachers, Fee Management

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

#define MAX_STUDENTS 500
#define MAX_COURSES 5
#define MAX_TEACHERS 50
#define MAX_ATTENDANCE 5000
#define MAX_GRADES 2500
#define MAX_FEES 1000

// ==================== STRUCTURES ====================

// Enhanced Student Structure
struct Stdinfo{
    char first_name[20];
    char last_name[20];
    int roll_no;
    float cgpa;
    char course_id[MAX_COURSES][10];
    int semester;
    char email[50];
    char phone[15];
    char address[100];
    char dob[11];
    char admission_date[11];
    char blood_group[5];
    char parent_name[40];
    char parent_phone[15];
    char status[15];
};

struct Attendance{
    int roll_no;
    char date[11];
    char status;
    char course_id[10];
};

struct Grade{
    int roll_no;
    char course_id[10];
    int semester;
    float assignment_marks;
    float midterm_marks;
    float final_marks;
    float total_marks;
    char letter_grade[3];
};

struct Teacher{
    int teacher_id;
    char first_name[20];
    char last_name[20];
    char department[30];
    char email[50];
    char assigned_courses[MAX_COURSES][10];
    int total_courses;
};

struct FeeRecord{
    int roll_no;
    int semester;
    float total_fee;
    float paid_amount;
    float pending_amount;
    char payment_date[11];
    char receipt_no[20];
};

// ==================== GLOBAL VARIABLES ====================

struct Stdinfo *student = NULL;
struct Attendance *attendance = NULL;
struct Grade *grades = NULL;
struct Teacher *teachers = NULL;
struct FeeRecord *fees = NULL;

int i = 0;
int attendance_count = 0;
int grade_count = 0;
int teacher_count = 0;
int fee_count = 0;

// ==================== FUNCTION PROTOTYPES ====================


void addStudent();
void searchStudent();
void displayBySemester();
void totalStudents();
void displayStatistics();
void deleteStudent();
void updateStudent();
void saveToFile();
void loadFromFile();
void displayStudents();
void markAttendance();
void viewAttendance();
void addGrades();
void viewTranscript();
void addTeacher();
void viewTeachers();
void recordFeePayment();
void viewFeeStatus();
void generateReports();
void backupData();
void exportToCSV();
void clearScreen();
void printHeader(char *title);
void printLine();
void getCurrentDate(char *buffer);
void calculateLetterGrade(float marks, char *grade);
void saveAttendanceToFile();
void loadAttendanceFromFile();
void saveGradesToFile();
void loadGradesFromFile();
void saveTeachersToFile();
void loadTeachersFromFile();
void saveFeesToFile();
void loadFeesFromFile();
void studentMenu();
void attendanceMenu();
void gradeMenu();
void teacherMenu();
void feeMenu();
void reportsMenu();
void searchTeacher();
void deleteTeacher();
void updateTeacher();
void viewAllGrades();
void viewAllFees();
void viewAttendanceSummary();

// ==================== UTILITY FUNCTIONS ====================

void clearScreen(){
    system("cls");
}

void printLine(){
    printf("========================================\n");
}

void printHeader(char *title){
    printLine();
    printf("\t%s\n", title);
    printLine();
}

void getCurrentDate(char *buffer){
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}

void calculateLetterGrade(float marks, char *grade){
    if(marks >= 90) strcpy(grade, "A+");
    else if(marks >= 85) strcpy(grade, "A");
    else if(marks >= 80) strcpy(grade, "A-");
    else if(marks >= 75) strcpy(grade, "B+");
    else if(marks >= 70) strcpy(grade, "B");
    else if(marks >= 65) strcpy(grade, "B-");
    else if(marks >= 60) strcpy(grade, "C+");
    else if(marks >= 55) strcpy(grade, "C");
    else if(marks >= 50) strcpy(grade, "C-");
    else strcpy(grade, "F");
}



void addStudent(){
    if(i >= MAX_STUDENTS){
        printf("Student limit reached! Cannot add more students.\n");
        return;
    }

    student = realloc(student, (i + 1) * sizeof(struct Stdinfo));
    if(student == NULL){
        printf("Dynamic Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    printHeader("ADD NEW STUDENT");
    
    printf("Enter First Name: ");
    scanf("%s", student[i].first_name);
    
    printf("Enter Last Name: ");
    scanf("%s", student[i].last_name);
    
    printf("Enter Roll Number: ");
    while(scanf("%d", &student[i].roll_no) != 1 || student[i].roll_no <= 0){
        printf("Invalid input! Enter a positive integer: ");
        while(getchar() != '\n');
    }
    
    // Check for duplicate roll number
    for(int j = 0; j < i; j++){
        if(student[j].roll_no == student[i].roll_no){
            printf("Error: Roll number already exists!\n");
            return;
        }
    }
    
    printf("Enter CGPA (0.0 to 4.0): ");
    while(1){
        if(scanf("%f", &student[i].cgpa) != 1){
            printf("Invalid input! Enter a valid number: ");
            while(getchar() != '\n');
        }
        else if(student[i].cgpa < 0.0 || student[i].cgpa > 4.0){
            printf("CGPA must be between 0.0 and 4.0: ");
        }
        else break;
    }
    
    printf("Enter Semester (1-8): ");
    while(scanf("%d", &student[i].semester) != 1 || student[i].semester <= 0 || student[i].semester > 8){
        printf("Invalid! Enter semester (1-8): ");
        while(getchar() != '\n');
    }
    
    printf("Enter Email: ");
    scanf("%s", student[i].email);
    
    printf("Enter Phone: ");
    scanf("%s", student[i].phone);
    
    printf("Enter Address: ");
    getchar();
    fgets(student[i].address, 100, stdin);
    student[i].address[strcspn(student[i].address, "\n")] = 0;
    
    printf("Enter Date of Birth (DD-MM-YYYY): ");
    scanf("%s", student[i].dob);
    
    printf("Enter Blood Group: ");
    scanf("%s", student[i].blood_group);
    
    printf("Enter Parent/Guardian Name: ");
    getchar();
    fgets(student[i].parent_name, 40, stdin);
    student[i].parent_name[strcspn(student[i].parent_name, "\n")] = 0;
    
    printf("Enter Parent Phone: ");
    scanf("%s", student[i].parent_phone);
    
    getCurrentDate(student[i].admission_date);
    strcpy(student[i].status, "Active");
    
    printf("\nEnter Course IDs (5 courses):\n");
    for(int j = 0; j < MAX_COURSES; j++){
        printf("Course %d: ", j + 1);
        scanf("%s", student[i].course_id[j]);
    }
    
    i++;
    saveToFile();
    printf("\n✓ Student added successfully!\n");
}

void searchStudent(){
    int choice, rollNo;
    char name[20];
    
    printHeader("SEARCH STUDENT");
    printf("1. Search by Roll Number\n");
    printf("2. Search by First Name\n");
    printLine();
    printf("Select choice: ");
    scanf("%d", &choice);
    
    switch(choice){
        case 1:
            printf("Enter Roll Number: ");
            scanf("%d", &rollNo);
            
            for(int j = 0; j < i; j++){
                if(rollNo == student[j].roll_no){
                    printHeader("STUDENT DETAILS");
                    printf("Name: %s %s\n", student[j].first_name, student[j].last_name);
                    printf("Roll Number: %d\n", student[j].roll_no);
                    printf("CGPA: %.2f\n", student[j].cgpa);
                    printf("Semester: %d\n", student[j].semester);
                    printf("Email: %s\n", student[j].email);
                    printf("Phone: %s\n", student[j].phone);
                    printf("Address: %s\n", student[j].address);
                    printf("DOB: %s\n", student[j].dob);
                    printf("Blood Group: %s\n", student[j].blood_group);
                    printf("Parent: %s (%s)\n", student[j].parent_name, student[j].parent_phone);
                    printf("Admission Date: %s\n", student[j].admission_date);
                    printf("Status: %s\n", student[j].status);
                    printf("\nCourses:\n");
                    for(int k = 0; k < MAX_COURSES; k++){
                        printf("  %d. %s\n", k + 1, student[j].course_id[k]);
                    }
                    printLine();
                    return;
                }
            }
            printf("No student found with Roll Number %d\n", rollNo);
            break;
            
        case 2:
            printf("Enter First Name: ");
            scanf("%s", name);
            
            for(int j = 0; j < i; j++){
                if(!strcmp(student[j].first_name, name)){
                    printHeader("STUDENT DETAILS");
                    printf("Name: %s %s\n", student[j].first_name, student[j].last_name);
                    printf("Roll Number: %d\n", student[j].roll_no);
                    printf("CGPA: %.2f\n", student[j].cgpa);
                    printf("Semester: %d\n", student[j].semester);
                    printf("Email: %s\n", student[j].email);
                    printf("Phone: %s\n", student[j].phone);
                    printLine();
                    return;
                }
            }
            printf("No student found with name: %s\n", name);
            break;
            
        default:
            printf("Invalid choice!\n");
    }
}

void displayBySemester(){
    if(i == 0){
        printf("No students to display.\n");
        return;
    }
    
    int semester;
    printf("Enter semester to filter (1-8): ");
    scanf("%d", &semester);
    
    int found = 0;
    printHeader("STUDENTS IN SEMESTER");
    printf("Semester: %d\n", semester);
    printLine();
    
    for(int j = 0; j < i; j++){
        if(student[j].semester == semester){
            found = 1;
            printf("%-20s %-15s Roll: %-6d CGPA: %.2f\n", 
                   student[j].first_name, student[j].last_name, 
                   student[j].roll_no, student[j].cgpa);
        }
    }
    
    if(!found){
        printf("No students found in semester %d\n", semester);
    }
    printLine();
}

void displayStatistics(){
    if(i == 0){
        printf("No data available.\n");
        return;
    }
    
    float total_cgpa = 0.0f;
    int *semester_count = (int*)calloc(8, sizeof(int));
    if(semester_count == NULL){
        printf("Memory allocation failed!\n");
        return;
    }
    
    for(int j = 0; j < i; j++){
        total_cgpa += student[j].cgpa;
        semester_count[student[j].semester - 1]++;
    }
    
    printHeader("STATISTICS");
    printf("Total Students: %d\n", i);
    printf("Average CGPA: %.2f\n", total_cgpa / i);
    printLine();
    
    printf("Students per Semester:\n");
    for(int j = 0; j < 8; j++){
        if(semester_count[j] > 0){
            printf("  Semester %d: %d students\n", j + 1, semester_count[j]);
        }
    }
    printLine();
    
    struct Stdinfo *topStudent = &student[0];
    for(int j = 1; j < i; j++){
        if(student[j].cgpa > topStudent->cgpa){
            topStudent = &student[j];
        }
    }
    
    printf("Top Student:\n");
    printf("  Name: %s %s\n", topStudent->first_name, topStudent->last_name);
    printf("  Roll Number: %d\n", topStudent->roll_no);
    printf("  CGPA: %.2f\n", topStudent->cgpa);
    printf("  Semester: %d\n", topStudent->semester);
    printLine();
    
    free(semester_count);
}

void totalStudents(){
    printHeader("STUDENT COUNT");
    printf("Total Students: %d\n", i);
    printf("Maximum Capacity: %d\n", MAX_STUDENTS);
    printf("Available Slots: %d\n", MAX_STUDENTS - i);
    printLine();
}

void deleteStudent(){
    int rollNo;
    printf("Enter Roll Number to delete: ");
    scanf("%d", &rollNo);
    
    for(int j = 0; j < i; j++){
        if(rollNo == student[j].roll_no){
            printf("Are you sure you want to delete %s %s? (1=Yes, 0=No): ", 
                   student[j].first_name, student[j].last_name);
            int confirm;
            scanf("%d", &confirm);
            
            if(confirm != 1){
                printf("Deletion cancelled.\n");
                return;
            }
            
            for(int k = j; k < i - 1; k++){
                student[k] = student[k + 1];
            }
            i--;
            
            if(i > 0){
                student = realloc(student, i * sizeof(struct Stdinfo));
                if(student == NULL){
                    printf("Memory allocation failed!\n");
                    exit(EXIT_FAILURE);
                }
            }
            else{
                free(student);
                student = NULL;
            }
            
            printf("✓ Student deleted successfully!\n");
            saveToFile();
            return;
        }
    }
    
    printf("Student with Roll Number %d not found.\n", rollNo);
}

void updateStudent(){
    int rollNo;
    printf("Enter Roll Number to update: ");
    scanf("%d", &rollNo);
    
    for(int j = 0; j < i; j++){
        if(student[j].roll_no == rollNo){
            printHeader("UPDATE STUDENT");
            printf("1. First Name\n");
            printf("2. Last Name\n");
            printf("3. Roll Number\n");
            printf("4. CGPA\n");
            printf("5. Semester\n");
            printf("6. Email\n");
            printf("7. Phone\n");
            printf("8. Courses\n");
            printf("9. Status\n");
            printLine();
            
            int choice;
            printf("Select field to update: ");
            scanf("%d", &choice);
            
            switch(choice){
                case 1:
                    printf("Enter new First Name: ");
                    scanf("%s", student[j].first_name);
                    break;
                case 2:
                    printf("Enter new Last Name: ");
                    scanf("%s", student[j].last_name);
                    break;
                case 3:
                    printf("Enter new Roll Number: ");
                    scanf("%d", &student[j].roll_no);
                    break;
                case 4:
                    printf("Enter new CGPA: ");
                    scanf("%f", &student[j].cgpa);
                    break;
                case 5:
                    printf("Enter new Semester: ");
                    scanf("%d", &student[j].semester);
                    break;
                case 6:
                    printf("Enter new Email: ");
                    scanf("%s", student[j].email);
                    break;
                case 7:
                    printf("Enter new Phone: ");
                    scanf("%s", student[j].phone);
                    break;
                case 8:
                    printf("Enter new courses:\n");
                    for(int k = 0; k < MAX_COURSES; k++){
                        printf("Course %d: ", k + 1);
                        scanf("%s", student[j].course_id[k]);
                    }
                    break;
                case 9:
                    printf("Enter new Status (Active/Inactive/Graduated): ");
                    scanf("%s", student[j].status);
                    break;
                default:
                    printf("Invalid choice!\n");
                    return;
            }
            
            printf("✓ Data updated successfully!\n");
            saveToFile();
            return;
        }
    }
    
    printf("Student with Roll Number %d not found.\n", rollNo);
}

void saveToFile(){
    FILE *fp = fopen("studentsData.txt", "w");
    if(fp == NULL){
        printf("Error: Could not open file!\n");
        return;
    }
    
    for(int j = 0; j < i; j++){
        fprintf(fp, "%s %s %d %f %d %s %s %s %s %s %s %s %s ", 
                student[j].first_name, student[j].last_name, student[j].roll_no,
                student[j].cgpa, student[j].semester, student[j].email, student[j].phone,
                student[j].address, student[j].dob, student[j].blood_group,
                student[j].parent_name, student[j].parent_phone, student[j].admission_date);
        fprintf(fp, "%s ", student[j].status);
        for(int k = 0; k < MAX_COURSES; k++){
            fprintf(fp, "%s ", student[j].course_id[k]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

void loadFromFile(){
    FILE *fp = fopen("studentsData.txt", "r");
    if(fp == NULL){
        return;
    }
    
    student = malloc(MAX_STUDENTS * sizeof(struct Stdinfo));
    if(student == NULL){
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    while(fscanf(fp, "%s %s %d %f %d %s %s %s %s %s %s %s %s %s", 
                  student[i].first_name, student[i].last_name, &student[i].roll_no,
                  &student[i].cgpa, &student[i].semester, student[i].email, student[i].phone,
                  student[i].address, student[i].dob, student[i].blood_group,
                  student[i].parent_name, student[i].parent_phone, student[i].admission_date,
                  student[i].status) == 14){
        for(int j = 0; j < MAX_COURSES; j++){
            fscanf(fp, "%s", student[i].course_id[j]);
        }
        i++;
    }
    fclose(fp);
}

void displayStudents(){
    if(i == 0){
        printf("No students to display.\n");
        return;
    }
    
    printHeader("ALL STUDENTS");
    printf("%-20s %-15s %-8s %-6s %-4s %-10s\n", 
           "First Name", "Last Name", "Roll No", "CGPA", "Sem", "Status");
    printLine();
    
    for(int j = 0; j < i; j++){
        printf("%-20s %-15s %-8d %-6.2f %-4d %-10s\n",
               student[j].first_name, student[j].last_name, student[j].roll_no,
               student[j].cgpa, student[j].semester, student[j].status);
    }
    printLine();
}

// ==================== ATTENDANCE MODULE ====================

void markAttendance(){
    if(i == 0){
        printf("No students in system!\n");
        return;
    }
    
    attendance = realloc(attendance, (attendance_count + 1) * sizeof(struct Attendance));
    if(attendance == NULL){
        printf("Memory allocation failed!\n");
        return;
    }
    
    printHeader("MARK ATTENDANCE");
    
    printf("Enter Roll Number: ");
    scanf("%d", &attendance[attendance_count].roll_no);
    
    int found = 0;
    for(int j = 0; j < i; j++){
        if(student[j].roll_no == attendance[attendance_count].roll_no){
            found = 1;
            printf("Student: %s %s\n", student[j].first_name, student[j].last_name);
            break;
        }
    }
    
    if(!found){
        printf("Student not found!\n");
        return;
    }
    
    printf("Enter Date (DD-MM-YYYY): ");
    scanf("%s", attendance[attendance_count].date);
    
    printf("Enter Course ID: ");
    scanf("%s", attendance[attendance_count].course_id);
    
    printf("Enter Status (P=Present, A=Absent, L=Leave): ");
    scanf(" %c", &attendance[attendance_count].status);
    
    attendance_count++;
    saveAttendanceToFile();
    printf("✓ Attendance marked successfully!\n");
}

void viewAttendance(){
    int rollNo;
    printf("Enter Roll Number: ");
    scanf("%d", &rollNo);
    
    int found = 0;
    int present = 0, absent = 0, leave = 0;
    
    printHeader("ATTENDANCE RECORD");
    printf("Roll Number: %d\n", rollNo);
    printLine();
    printf("%-12s %-10s %-8s\n", "Date", "Course", "Status");
    printLine();
    
    for(int j = 0; j < attendance_count; j++){
        if(attendance[j].roll_no == rollNo){
            found = 1;
            printf("%-12s %-10s %-8c\n", 
                   attendance[j].date, attendance[j].course_id, attendance[j].status);
            
            if(attendance[j].status == 'P') present++;
            else if(attendance[j].status == 'A') absent++;
            else if(attendance[j].status == 'L') leave++;
        }
    }
    
    if(!found){
        printf("No attendance records found.\n");
    }
    else{
        int total = present + absent + leave;
        float percentage = (total > 0) ? ((float)present / total) * 100 : 0;
        printLine();
        printf("Present: %d | Absent: %d | Leave: %d\n", present, absent, leave);
        printf("Attendance Percentage: %.2f%%\n", percentage);
        
        if(percentage < 75){
            printf("⚠ WARNING: Low attendance!\n");
        }
    }
    printLine();
}

void saveAttendanceToFile(){
    FILE *fp = fopen("attendance.txt", "w");
    if(fp == NULL){
        printf("Error: Could not open attendance file!\n");
        return;
    }
    
    for(int j = 0; j < attendance_count; j++){
        fprintf(fp, "%d %s %c %s\n", 
                attendance[j].roll_no, attendance[j].date, 
                attendance[j].status, attendance[j].course_id);
    }
    fclose(fp);
}

void loadAttendanceFromFile(){
    FILE *fp = fopen("attendance.txt", "r");
    if(fp == NULL) return;
    
    attendance = malloc(MAX_ATTENDANCE * sizeof(struct Attendance));
    if(attendance == NULL){
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    while(fscanf(fp, "%d %s %c %s", 
                  &attendance[attendance_count].roll_no, attendance[attendance_count].date,
                  &attendance[attendance_count].status, attendance[attendance_count].course_id) == 4){
        attendance_count++;
    }
    fclose(fp);
}

void viewAttendanceSummary(){
    if(attendance_count == 0){
        printf("No attendance records found.\n");
        return;
    }
    
    printHeader("ATTENDANCE SUMMARY");
    printf("Total Records: %d\n", attendance_count);
    printLine();
    printf("%-8s %-12s %-10s %-8s\n", "Roll No", "Date", "Course", "Status");
    printLine();
    for(int j = 0; j < attendance_count; j++){
        char statusStr[10];
        if(attendance[j].status == 'P') strcpy(statusStr, "Present");
        else if(attendance[j].status == 'A') strcpy(statusStr, "Absent");
        else strcpy(statusStr, "Leave");
        printf("%-8d %-12s %-10s %-8s\n",
               attendance[j].roll_no, attendance[j].date,
               attendance[j].course_id, statusStr);
    }
    printLine();
}

void attendanceMenu(){
    int choice;
    while(1){
        printHeader("ATTENDANCE MANAGEMENT");
        printf("1. Mark Attendance\n");
        printf("2. View Student Attendance\n");
        printf("3. View All Attendance Records\n");
        printf("4. Attendance Summary Report\n");
        printf("0. Back to Main Menu\n");
        printLine();
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice){
            case 1: markAttendance(); break;
            case 2: viewAttendance(); break;
            case 3: viewAttendanceSummary(); break;
            case 4: generateReports(); break;
            case 0: return;
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// ==================== GRADE MODULE ====================

void addGrades(){
    if(i == 0){
        printf("No students in system!\n");
        return;
    }
    
    grades = realloc(grades, (grade_count + 1) * sizeof(struct Grade));
    if(grades == NULL){
        printf("Memory allocation failed!\n");
        return;
    }
    
    printHeader("ADD GRADES");
    
    printf("Enter Roll Number: ");
    scanf("%d", &grades[grade_count].roll_no);
    
    int found = 0;
    for(int j = 0; j < i; j++){
        if(student[j].roll_no == grades[grade_count].roll_no){
            found = 1;
            printf("Student: %s %s\n", student[j].first_name, student[j].last_name);
            break;
        }
    }
    
    if(!found){
        printf("Student not found!\n");
        return;
    }
    
    printf("Enter Course ID: ");
    scanf("%s", grades[grade_count].course_id);
    
    printf("Enter Semester: ");
    scanf("%d", &grades[grade_count].semester);
    
    printf("Enter Assignment Marks (out of 20): ");
    scanf("%f", &grades[grade_count].assignment_marks);
    
    printf("Enter Midterm Marks (out of 30): ");
    scanf("%f", &grades[grade_count].midterm_marks);
    
    printf("Enter Final Marks (out of 50): ");
    scanf("%f", &grades[grade_count].final_marks);
    
    grades[grade_count].total_marks = grades[grade_count].assignment_marks + 
                                       grades[grade_count].midterm_marks + 
                                       grades[grade_count].final_marks;
    
    calculateLetterGrade(grades[grade_count].total_marks, grades[grade_count].letter_grade);
    
    grade_count++;
    saveGradesToFile();
    printf("✓ Grades added successfully!\n");
    printf("Total Marks: %.2f/100\n", grades[grade_count - 1].total_marks);
    printf("Letter Grade: %s\n", grades[grade_count - 1].letter_grade);
}

void viewTranscript(){
    int rollNo;
    printf("Enter Roll Number: ");
    scanf("%d", &rollNo);
    
    int found = 0;
    
    for(int j = 0; j < i; j++){
        if(student[j].roll_no == rollNo){
            printHeader("STUDENT TRANSCRIPT");
            printf("Name: %s %s\n", student[j].first_name, student[j].last_name);
            printf("Roll Number: %d\n", student[j].roll_no);
            printf("CGPA: %.2f\n", student[j].cgpa);
            printLine();
            break;
        }
    }
    
    printf("%-10s %-4s %-8s %-8s %-8s %-8s %-6s\n", 
           "Course", "Sem", "Assign", "Midterm", "Final", "Total", "Grade");
    printLine();
    
    for(int j = 0; j < grade_count; j++){
        if(grades[j].roll_no == rollNo){
            found = 1;
            printf("%-10s %-4d %-8.1f %-8.1f %-8.1f %-8.1f %-6s\n",
                   grades[j].course_id, grades[j].semester,
                   grades[j].assignment_marks, grades[j].midterm_marks,
                   grades[j].final_marks, grades[j].total_marks,
                   grades[j].letter_grade);
        }
    }
    
    if(!found){
        printf("No grade records found.\n");
    }
    printLine();
}

void saveGradesToFile(){
    FILE *fp = fopen("grades.txt", "w");
    if(fp == NULL){
        printf("Error: Could not open grades file!\n");
        return;
    }
    
    for(int j = 0; j < grade_count; j++){
        fprintf(fp, "%d %s %d %f %f %f %f %s\n",
                grades[j].roll_no, grades[j].course_id, grades[j].semester,
                grades[j].assignment_marks, grades[j].midterm_marks,
                grades[j].final_marks, grades[j].total_marks, grades[j].letter_grade);
    }
    fclose(fp);
}

void loadGradesFromFile(){
    FILE *fp = fopen("grades.txt", "r");
    if(fp == NULL) return;
    
    grades = malloc(MAX_GRADES * sizeof(struct Grade));
    if(grades == NULL){
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    while(fscanf(fp, "%d %s %d %f %f %f %f %s",
                  &grades[grade_count].roll_no, grades[grade_count].course_id,
                  &grades[grade_count].semester, &grades[grade_count].assignment_marks,
                  &grades[grade_count].midterm_marks, &grades[grade_count].final_marks,
                  &grades[grade_count].total_marks, grades[grade_count].letter_grade) == 8){
        grade_count++;
    }
    fclose(fp);
}

void viewAllGrades(){
    if(grade_count == 0){
        printf("No grade records found.\n");
        return;
    }
    
    printHeader("ALL GRADE RECORDS");
    printf("%-8s %-10s %-4s %-8s %-8s %-8s %-8s %-6s\n",
           "Roll No", "Course", "Sem", "Assign", "Midterm", "Final", "Total", "Grade");
    printLine();
    for(int j = 0; j < grade_count; j++){
        printf("%-8d %-10s %-4d %-8.1f %-8.1f %-8.1f %-8.1f %-6s\n",
               grades[j].roll_no, grades[j].course_id, grades[j].semester,
               grades[j].assignment_marks, grades[j].midterm_marks,
               grades[j].final_marks, grades[j].total_marks,
               grades[j].letter_grade);
    }
    printLine();
    printf("Total Records: %d\n", grade_count);
    printLine();
}

void gradeMenu(){
    int choice;
    while(1){
        printHeader("GRADE MANAGEMENT");
        printf("1. Add Grades\n");
        printf("2. View Student Transcript\n");
        printf("3. View All Grade Records\n");
        printf("4. Top Performers (CGPA >= 3.5)\n");
        printf("5. Students on Probation (CGPA < 2.0)\n");
        printf("0. Back to Main Menu\n");
        printLine();
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice){
            case 1: addGrades(); break;
            case 2: viewTranscript(); break;
            case 3: viewAllGrades(); break;
            case 4: {
                printHeader("TOP PERFORMERS");
                int found = 0;
                for(int j = 0; j < i; j++){
                    if(student[j].cgpa >= 3.5){
                        printf("%s %s - Roll: %d - CGPA: %.2f\n",
                               student[j].first_name, student[j].last_name,
                               student[j].roll_no, student[j].cgpa);
                        found = 1;
                    }
                }
                if(!found) printf("No top performers found.\n");
                printLine();
                break;
            }
            case 5: {
                printHeader("STUDENTS ON PROBATION");
                int found = 0;
                for(int j = 0; j < i; j++){
                    if(student[j].cgpa < 2.0){
                        printf("%s %s - Roll: %d - CGPA: %.2f\n",
                               student[j].first_name, student[j].last_name,
                               student[j].roll_no, student[j].cgpa);
                        found = 1;
                    }
                }
                if(!found) printf("No students on probation.\n");
                printLine();
                break;
            }
            case 0: return;
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// ==================== TEACHER MODULE ====================

void addTeacher(){
    if(teacher_count >= MAX_TEACHERS){
        printf("Teacher limit reached!\n");
        return;
    }
    
    teachers = realloc(teachers, (teacher_count + 1) * sizeof(struct Teacher));
    if(teachers == NULL){
        printf("Memory allocation failed!\n");
        return;
    }
    
    printHeader("ADD TEACHER");
    
    printf("Enter Teacher ID: ");
    scanf("%d", &teachers[teacher_count].teacher_id);
    
    printf("Enter First Name: ");
    scanf("%s", teachers[teacher_count].first_name);
    
    printf("Enter Last Name: ");
    scanf("%s", teachers[teacher_count].last_name);
    
    printf("Enter Department: ");
    scanf("%s", teachers[teacher_count].department);
    
    printf("Enter Email: ");
    scanf("%s", teachers[teacher_count].email);
    
    printf("Enter number of courses (max %d): ", MAX_COURSES);
    scanf("%d", &teachers[teacher_count].total_courses);
    
    if(teachers[teacher_count].total_courses > MAX_COURSES){
        teachers[teacher_count].total_courses = MAX_COURSES;
    }
    
    printf("Enter Course IDs:\n");
    for(int j = 0; j < teachers[teacher_count].total_courses; j++){
        printf("Course %d: ", j + 1);
        scanf("%s", teachers[teacher_count].assigned_courses[j]);
    }
    
    teacher_count++;
    saveTeachersToFile();
    printf("✓ Teacher added successfully!\n");
}

void viewTeachers(){
    if(teacher_count == 0){
        printf("No teachers in system.\n");
        return;
    }
    
    printHeader("ALL TEACHERS");
    printf("%-6s %-15s %-15s %-20s %-30s\n", 
           "ID", "First Name", "Last Name", "Department", "Email");
    printLine();
    
    for(int j = 0; j < teacher_count; j++){
        printf("%-6d %-15s %-15s %-20s %-30s\n",
               teachers[j].teacher_id, teachers[j].first_name, teachers[j].last_name,
               teachers[j].department, teachers[j].email);
    }
    printLine();
}

void saveTeachersToFile(){
    FILE *fp = fopen("teachers.txt", "w");
    if(fp == NULL){
        printf("Error: Could not open teachers file!\n");
        return;
    }
    
    for(int j = 0; j < teacher_count; j++){
        fprintf(fp, "%d %s %s %s %s %d ",
                teachers[j].teacher_id, teachers[j].first_name, teachers[j].last_name,
                teachers[j].department, teachers[j].email, teachers[j].total_courses);
        for(int k = 0; k < teachers[j].total_courses; k++){
            fprintf(fp, "%s ", teachers[j].assigned_courses[k]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}

void loadTeachersFromFile(){
    FILE *fp = fopen("teachers.txt", "r");
    if(fp == NULL) return;
    
    teachers = malloc(MAX_TEACHERS * sizeof(struct Teacher));
    if(teachers == NULL){
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    while(fscanf(fp, "%d %s %s %s %s %d",
                  &teachers[teacher_count].teacher_id, teachers[teacher_count].first_name,
                  teachers[teacher_count].last_name, teachers[teacher_count].department,
                  teachers[teacher_count].email, &teachers[teacher_count].total_courses) == 6){
        for(int j = 0; j < teachers[teacher_count].total_courses; j++){
            fscanf(fp, "%s", teachers[teacher_count].assigned_courses[j]);
        }
        teacher_count++;
    }
    fclose(fp);
}

void searchTeacher(){
    if(teacher_count == 0){
        printf("No teachers in system.\n");
        return;
    }
    
    int id;
    printHeader("SEARCH TEACHER");
    printf("Enter Teacher ID: ");
    scanf("%d", &id);
    
    for(int j = 0; j < teacher_count; j++){
        if(teachers[j].teacher_id == id){
            printHeader("TEACHER DETAILS");
            printf("Teacher ID  : %d\n", teachers[j].teacher_id);
            printf("Name        : %s %s\n", teachers[j].first_name, teachers[j].last_name);
            printf("Department  : %s\n", teachers[j].department);
            printf("Email       : %s\n", teachers[j].email);
            printf("Courses     : %d\n", teachers[j].total_courses);
            for(int k = 0; k < teachers[j].total_courses; k++){
                printf("  Course %d  : %s\n", k + 1, teachers[j].assigned_courses[k]);
            }
            printLine();
            return;
        }
    }
    printf("Teacher with ID %d not found.\n", id);
}

void deleteTeacher(){
    if(teacher_count == 0){
        printf("No teachers in system.\n");
        return;
    }
    
    int id;
    printHeader("DELETE TEACHER");
    printf("Enter Teacher ID to delete: ");
    scanf("%d", &id);
    
    for(int j = 0; j < teacher_count; j++){
        if(teachers[j].teacher_id == id){
            printf("Are you sure you want to delete %s %s? (1=Yes, 0=No): ",
                   teachers[j].first_name, teachers[j].last_name);
            int confirm;
            scanf("%d", &confirm);
            if(confirm != 1){
                printf("Deletion cancelled.\n");
                return;
            }
            for(int k = j; k < teacher_count - 1; k++){
                teachers[k] = teachers[k + 1];
            }
            teacher_count--;
            saveTeachersToFile();
            printf("Teacher deleted successfully!\n");
            return;
        }
    }
    printf("Teacher with ID %d not found.\n", id);
}

void updateTeacher(){
    if(teacher_count == 0){
        printf("No teachers in system.\n");
        return;
    }
    
    int id;
    printHeader("UPDATE TEACHER");
    printf("Enter Teacher ID to update: ");
    scanf("%d", &id);
    
    for(int j = 0; j < teacher_count; j++){
        if(teachers[j].teacher_id == id){
            printf("1. First Name\n");
            printf("2. Last Name\n");
            printf("3. Department\n");
            printf("4. Email\n");
            printf("5. Assigned Courses\n");
            printLine();
            int choice;
            printf("Select field to update: ");
            scanf("%d", &choice);
            switch(choice){
                case 1:
                    printf("Enter new First Name: ");
                    scanf("%s", teachers[j].first_name);
                    break;
                case 2:
                    printf("Enter new Last Name: ");
                    scanf("%s", teachers[j].last_name);
                    break;
                case 3:
                    printf("Enter new Department: ");
                    scanf("%s", teachers[j].department);
                    break;
                case 4:
                    printf("Enter new Email: ");
                    scanf("%s", teachers[j].email);
                    break;
                case 5:
                    printf("Enter number of courses (max %d): ", MAX_COURSES);
                    scanf("%d", &teachers[j].total_courses);
                    if(teachers[j].total_courses > MAX_COURSES)
                        teachers[j].total_courses = MAX_COURSES;
                    for(int k = 0; k < teachers[j].total_courses; k++){
                        printf("Course %d: ", k + 1);
                        scanf("%s", teachers[j].assigned_courses[k]);
                    }
                    break;
                default:
                    printf("Invalid choice!\n");
                    return;
            }
            saveTeachersToFile();
            printf("Teacher updated successfully!\n");
            return;
        }
    }
    printf("Teacher with ID %d not found.\n", id);
}

void teacherMenu(){
    int choice;
    while(1){
        printHeader("TEACHER MANAGEMENT");
        printf("1. Add Teacher\n");
        printf("2. View All Teachers\n");
        printf("3. Search Teacher\n");
        printf("4. Update Teacher Info\n");
        printf("5. Delete Teacher\n");
        printf("6. Total Teachers\n");
        printf("0. Back to Main Menu\n");
        printLine();
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice){
            case 1: addTeacher(); break;
            case 2: viewTeachers(); break;
            case 3: searchTeacher(); break;
            case 4: updateTeacher(); break;
            case 5: deleteTeacher(); break;
            case 6:
                printHeader("TEACHER COUNT");
                printf("Total Teachers  : %d\n", teacher_count);
                printf("Maximum Capacity: %d\n", MAX_TEACHERS);
                printf("Available Slots : %d\n", MAX_TEACHERS - teacher_count);
                printLine();
                break;
            case 0: return;
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// ==================== FEE MODULE ====================

void recordFeePayment(){
    if(i == 0){
        printf("No students in system!\n");
        return;
    }
    
    fees = realloc(fees, (fee_count + 1) * sizeof(struct FeeRecord));
    if(fees == NULL){
        printf("Memory allocation failed!\n");
        return;
    }
    
    printHeader("RECORD FEE PAYMENT");
    
    printf("Enter Roll Number: ");
    scanf("%d", &fees[fee_count].roll_no);
    
    int found = 0;
    for(int j = 0; j < i; j++){
        if(student[j].roll_no == fees[fee_count].roll_no){
            found = 1;
            printf("Student: %s %s\n", student[j].first_name, student[j].last_name);
            break;
        }
    }
    
    if(!found){
        printf("Student not found!\n");
        return;
    }
    
    printf("Enter Semester: ");
    scanf("%d", &fees[fee_count].semester);
    
    printf("Enter Total Fee: ");
    scanf("%f", &fees[fee_count].total_fee);
    
    printf("Enter Paid Amount: ");
    scanf("%f", &fees[fee_count].paid_amount);
    
    fees[fee_count].pending_amount = fees[fee_count].total_fee - fees[fee_count].paid_amount;
    
    getCurrentDate(fees[fee_count].payment_date);
    
    sprintf(fees[fee_count].receipt_no, "RCP%d%d", fees[fee_count].roll_no, fee_count + 1);
    
    fee_count++;
    saveFeesToFile();
    printf("✓ Payment recorded successfully!\n");
    printf("Receipt No: %s\n", fees[fee_count - 1].receipt_no);
    printf("Pending Amount: %.2f\n", fees[fee_count - 1].pending_amount);
}

void viewFeeStatus(){
    int rollNo;
    printf("Enter Roll Number: ");
    scanf("%d", &rollNo);
    
    int found = 0;
    float total_pending = 0;
    
    printHeader("FEE STATUS");
    printf("Roll Number: %d\n", rollNo);
    printLine();
    printf("%-4s %-12s %-10s %-10s %-10s %-15s\n", 
           "Sem", "Receipt", "Total", "Paid", "Pending", "Date");
    printLine();
    
    for(int j = 0; j < fee_count; j++){
        if(fees[j].roll_no == rollNo){
            found = 1;
            printf("%-4d %-12s %-10.2f %-10.2f %-10.2f %-15s\n",
                   fees[j].semester, fees[j].receipt_no,
                   fees[j].total_fee, fees[j].paid_amount,
                   fees[j].pending_amount, fees[j].payment_date);
            total_pending += fees[j].pending_amount;
        }
    }
    
    if(!found){
        printf("No fee records found.\n");
    }
    else{
        printLine();
        printf("Total Pending: %.2f\n", total_pending);
        if(total_pending > 0){
            printf("⚠ WARNING: Outstanding fees!\n");
        }
    }
    printLine();
}

void saveFeesToFile(){
    FILE *fp = fopen("fees.txt", "w");
    if(fp == NULL){
        printf("Error: Could not open fees file!\n");
        return;
    }
    
    for(int j = 0; j < fee_count; j++){
        fprintf(fp, "%d %d %f %f %f %s %s\n",
                fees[j].roll_no, fees[j].semester, fees[j].total_fee,
                fees[j].paid_amount, fees[j].pending_amount,
                fees[j].payment_date, fees[j].receipt_no);
    }
    fclose(fp);
}

void loadFeesFromFile(){
    FILE *fp = fopen("fees.txt", "r");
    if(fp == NULL) return;
    
    fees = malloc(MAX_FEES * sizeof(struct FeeRecord));
    if(fees == NULL){
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    while(fscanf(fp, "%d %d %f %f %f %s %s",
                  &fees[fee_count].roll_no, &fees[fee_count].semester,
                  &fees[fee_count].total_fee, &fees[fee_count].paid_amount,
                  &fees[fee_count].pending_amount, fees[fee_count].payment_date,
                  fees[fee_count].receipt_no) == 7){
        fee_count++;
    }
    fclose(fp);
}

void viewAllFees(){
    if(fee_count == 0){
        printf("No fee records found.\n");
        return;
    }
    
    float total_collected = 0, total_pending = 0;
    printHeader("ALL FEE RECORDS");
    printf("%-8s %-4s %-12s %-10s %-10s %-10s %-12s\n",
           "Roll No", "Sem", "Receipt", "Total", "Paid", "Pending", "Date");
    printLine();
    for(int j = 0; j < fee_count; j++){
        printf("%-8d %-4d %-12s %-10.2f %-10.2f %-10.2f %-12s\n",
               fees[j].roll_no, fees[j].semester, fees[j].receipt_no,
               fees[j].total_fee, fees[j].paid_amount,
               fees[j].pending_amount, fees[j].payment_date);
        total_collected += fees[j].paid_amount;
        total_pending += fees[j].pending_amount;
    }
    printLine();
    printf("Total Collected : %.2f\n", total_collected);
    printf("Total Pending   : %.2f\n", total_pending);
    printf("Total Records   : %d\n", fee_count);
    printLine();
}

void feeMenu(){
    int choice;
    while(1){
        printHeader("FEE MANAGEMENT");
        printf("1. Record Fee Payment\n");
        printf("2. View Student Fee Status\n");
        printf("3. View All Fee Records\n");
        printf("4. Fee Defaulters List\n");
        printf("5. Fee Collection Summary\n");
        printf("0. Back to Main Menu\n");
        printLine();
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice){
            case 1: recordFeePayment(); break;
            case 2: viewFeeStatus(); break;
            case 3: viewAllFees(); break;
            case 4: {
                printHeader("FEE DEFAULTERS");
                int found = 0;
                for(int j = 0; j < fee_count; j++){
                    if(fees[j].pending_amount > 0){
                        for(int k = 0; k < i; k++){
                            if(student[k].roll_no == fees[j].roll_no){
                                printf("%s %s (Roll: %d) - Pending: %.2f\n",
                                       student[k].first_name, student[k].last_name,
                                       student[k].roll_no, fees[j].pending_amount);
                                found = 1;
                                break;
                            }
                        }
                    }
                }
                if(!found) printf("No fee defaulters found.\n");
                printLine();
                break;
            }
            case 5: {
                float collected = 0, pending = 0;
                printHeader("FEE COLLECTION SUMMARY");
                for(int j = 0; j < fee_count; j++){
                    collected += fees[j].paid_amount;
                    pending += fees[j].pending_amount;
                }
                printf("Total Fee Records : %d\n", fee_count);
                printf("Total Collected   : %.2f\n", collected);
                printf("Total Pending     : %.2f\n", pending);
                printf("Total Amount      : %.2f\n", collected + pending);
                printLine();
                break;
            }
            case 0: return;
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// ==================== REPORTS & UTILITIES ====================

void generateReports(){
    printHeader("SYSTEM REPORTS");
    
    printf("1. Low Attendance Students (<75%%)\n");
    printf("2. Fee Defaulters\n");
    printf("3. Top Performers\n");
    printf("4. Students on Probation (CGPA < 2.0)\n");
    printLine();
    
    int choice;
    printf("Select report: ");
    scanf("%d", &choice);
    
    switch(choice){
        case 1: {
            printHeader("LOW ATTENDANCE STUDENTS");
            for(int j = 0; j < i; j++){
                int present = 0, total = 0;
                for(int k = 0; k < attendance_count; k++){
                    if(attendance[k].roll_no == student[j].roll_no){
                        total++;
                        if(attendance[k].status == 'P') present++;
                    }
                }
                if(total > 0){
                    float percentage = ((float)present / total) * 100;
                    if(percentage < 75){
                        printf("%s %s (Roll: %d) - %.2f%%\n",
                               student[j].first_name, student[j].last_name,
                               student[j].roll_no, percentage);
                    }
                }
            }
            printLine();
            break;
        }
        case 2: {
            printHeader("FEE DEFAULTERS");
            for(int j = 0; j < fee_count; j++){
                if(fees[j].pending_amount > 0){
                    for(int k = 0; k < i; k++){
                        if(student[k].roll_no == fees[j].roll_no){
                            printf("%s %s (Roll: %d) - Pending: %.2f\n",
                                   student[k].first_name, student[k].last_name,
                                   student[k].roll_no, fees[j].pending_amount);
                            break;
                        }
                    }
                }
            }
            printLine();
            break;
        }
        case 3: {
            printHeader("TOP PERFORMERS");
            for(int j = 0; j < i; j++){
                if(student[j].cgpa >= 3.5){
                    printf("%s %s (Roll: %d) - CGPA: %.2f\n",
                           student[j].first_name, student[j].last_name,
                           student[j].roll_no, student[j].cgpa);
                }
            }
            printLine();
            break;
        }
        case 4: {
            printHeader("STUDENTS ON PROBATION");
            for(int j = 0; j < i; j++){
                if(student[j].cgpa < 2.0){
                    printf("%s %s (Roll: %d) - CGPA: %.2f\n",
                           student[j].first_name, student[j].last_name,
                           student[j].roll_no, student[j].cgpa);
                }
            }
            printLine();
            break;
        }
        default:
            printf("Invalid choice!\n");
    }
}

void backupData(){
    printHeader("BACKUP DATA");
    
    char timestamp[20];
    getCurrentDate(timestamp);
    
    char backup_file[100];
    sprintf(backup_file, "studentsData_backup_%s.txt", timestamp);
    
    FILE *src = fopen("studentsData.txt", "r");
    FILE *dest = fopen(backup_file, "w");
    
    if(src == NULL || dest == NULL){
        printf("Error: Could not create backup!\n");
        return;
    }
    
    char ch;
    while((ch = fgetc(src)) != EOF){
        fputc(ch, dest);
    }
    
    fclose(src);
    fclose(dest);
    
    printf("✓ Backup created: %s\n", backup_file);
    printLine();
}

void exportToCSV(){
    printHeader("EXPORT TO CSV");
    
    FILE *fp = fopen("students_export.csv", "w");
    if(fp == NULL){
        printf("Error: Could not create CSV file!\n");
        return;
    }
    
    fprintf(fp, "First Name,Last Name,Roll No,CGPA,Semester,Email,Phone,Status\n");
    
    for(int j = 0; j < i; j++){
        fprintf(fp, "%s,%s,%d,%.2f,%d,%s,%s,%s\n",
                student[j].first_name, student[j].last_name, student[j].roll_no,
                student[j].cgpa, student[j].semester, student[j].email,
                student[j].phone, student[j].status);
    }
    
    fclose(fp);
    printf("✓ Data exported to students_export.csv\n");
    printLine();
}

void reportsMenu(){
    int choice;
    while(1){
        printHeader("REPORTS & UTILITIES");
        printf("1. Generate Reports\n");
        printf("2. Backup Student Data\n");
        printf("3. Export Students to CSV\n");
        printf("4. System Summary\n");
        printf("0. Back to Main Menu\n");
        printLine();
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice){
            case 1: generateReports(); break;
            case 2: backupData(); break;
            case 3: exportToCSV(); break;
            case 4:
                printHeader("SYSTEM SUMMARY");
                printf("Total Students    : %d / %d\n", i, MAX_STUDENTS);
                printf("Total Teachers    : %d / %d\n", teacher_count, MAX_TEACHERS);
                printf("Attendance Records: %d\n", attendance_count);
                printf("Grade Records     : %d\n", grade_count);
                printf("Fee Records       : %d\n", fee_count);
                printLine();
                break;
            case 0: return;
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// ==================== STUDENT MENU ====================

void studentMenu(){
    int choice;
    while(1){
        printHeader("STUDENT MANAGEMENT");
        printf("1. Add Student\n");
        printf("2. Search Student\n");
        printf("3. Display All Students\n");
        printf("4. Filter by Semester\n");
        printf("5. Update Student\n");
        printf("6. Delete Student\n");
        printf("7. Student Statistics\n");
        printf("8. Total Students\n");
        printf("0. Back to Main Menu\n");
        printLine();
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice){
            case 1: addStudent(); break;
            case 2: searchStudent(); break;
            case 3: displayStudents(); break;
            case 4: displayBySemester(); break;
            case 5: updateStudent(); break;
            case 6: deleteStudent(); break;
            case 7: displayStatistics(); break;
            case 8: totalStudents(); break;
            case 0: return;
            default: printf("Invalid choice! Try again.\n");
        }
    }
}

// ==================== MAIN FUNCTION ====================

int main(void){
    int choice;
    
    student = (struct Stdinfo*)malloc(sizeof(struct Stdinfo));
    if(student == NULL){
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    
    loadFromFile();
    loadAttendanceFromFile();
    loadGradesFromFile();
    loadTeachersFromFile();
    loadFeesFromFile();
    
    printf("\n");
    printLine();
    printf("\tSCHOOL MANAGEMENT SYSTEM\n");
    printf("\t   Enhanced Version\n");
    printLine();
    printf("\nData loaded successfully!\n");
    printf("Students: %d | Attendance: %d | Grades: %d\n", i, attendance_count, grade_count);
    printf("Teachers: %d | Fee Records: %d\n", teacher_count, fee_count);
    printLine();
    printf("\nPress Enter to continue...");
    getchar();
    
    while(1){
        clearScreen();
        printHeader("MAIN MENU");
        printf("1. Student Management\n");
        printf("2. Attendance Management\n");
        printf("3. Grade Management\n");
        printf("4. Teacher Management\n");
        printf("5. Fee Management\n");
        printf("6. Reports & Utilities\n");
        printf("\n0. Exit\n");
        printLine();
        printf("Enter choice: ");
        scanf("%d", &choice);
        
        switch(choice){
            case 1: studentMenu(); break;
            case 2: attendanceMenu(); break;
            case 3: gradeMenu(); break;
            case 4: teacherMenu(); break;
            case 5: feeMenu(); break;
            case 6: reportsMenu(); break;
            case 0:
                printf("\nSaving all data...\n");
                saveToFile();
                saveAttendanceToFile();
                saveGradesToFile();
                saveTeachersToFile();
                saveFeesToFile();
                
                if(student != NULL) free(student);
                if(attendance != NULL) free(attendance);
                if(grades != NULL) free(grades);
                if(teachers != NULL) free(teachers);
                if(fees != NULL) free(fees);
                
                printf("\nAll data saved successfully!\n");
                printf("Thank you for using University Management System!\n");
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
        
        printf("\nPress Enter to continue...");
        getchar();
        getchar();
    }
    
    return 0;
}
