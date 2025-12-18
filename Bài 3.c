#include <stdio.h>

// Định nghĩa cấu trúc Student (giống Bài 1)
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm in tiêu đề bảng
void printHeader() {
    printf("+------+------------------------------+-----+------+\n");
    printf("| ID   | Name                         | Age | GPA  |\n");
    printf("+------+------------------------------+-----+------+\n");
}

// Hàm in 1 sinh viên theo dạng bảng
void printStudent(Student s) {
    printf("| %-4d | %-28s | %-3d | %-4.2f |\n", s.id, s.name, s.age, s.gpa);
}

// Hàm in chân bảng
void printFooter() {
    printf("+------+------------------------------+-----+------+\n");
}

// Hàm saveToFile lưu toàn bộ danh sách sinh viên vào file students.txt
void saveToFile(Student students[], int n) {
    FILE *f = fopen("students.txt", "w");
    if (f == NULL) {
        printf("Khong the mo file students.txt de ghi!\n");
        return;
    }

    // Ghi tiêu đề cột (tùy chọn)
    fprintf(f, "ID,Name,Age,GPA\n");

    // Ghi từng sinh viên trên một dòng dạng CSV
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d,%s,%d,%.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }

    fclose(f);
    printf("Da luu danh sach sinh vien vao file students.txt\n");
}

int main() {
    // Khởi tạo sẵn 3 sinh viên (dựa vào Bài 1)
    Student students[3] = {
        {1, "Nguyen Van A", 20, 3.50},
        {2, "Tran Thi B",   19, 3.80},
        {3, "Le Van C",     21, 2.95}
    };

    // In danh sách sinh viên dạng bảng
    printHeader();
    for (int i = 0; i < 3; i++) {
        printStudent(students[i]);
    }
    printFooter();

    // Lưu danh sách sinh viên vào file
    saveToFile(students, 3);

    return 0;
}


