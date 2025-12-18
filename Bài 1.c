#include <stdio.h>

// Định nghĩa cấu trúc Student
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

int main() {
    // Khởi tạo sẵn 3 sinh viên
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

    return 0;
}


