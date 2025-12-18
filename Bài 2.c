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
    Student students[5];
    int n;

    // Nhập số lượng sinh viên
    do {
        printf("Nhap so luong sinh vien (1-5): ");
        scanf("%d", &n);
        if (n < 1 || n > 5) {
            printf("So luong khong hop le, vui long nhap lai!\n");
        }
    } while (n < 1 || n > 5);

    // Nhập thông tin từng sinh viên
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);

        printf("ID: ");
        scanf("%d", &students[i].id);

        // Xóa bộ đệm xuống dòng còn lại trước khi dùng fgets nếu cần
        // nhưng để đơn giản, ta dùng scanf với định dạng tránh lỗi trôi lệnh
        printf("Name (khong co dau cach, vi du: Nguyen_Van_A): ");
        scanf("%49s", students[i].name);

        printf("Age: ");
        scanf("%d", &students[i].age);

        printf("GPA: ");
        scanf("%f", &students[i].gpa);
    }

    // In danh sách sinh viên dạng bảng
    printf("\nDanh sach sinh vien:\n");
    printHeader();
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
    printFooter();

    return 0;
}


