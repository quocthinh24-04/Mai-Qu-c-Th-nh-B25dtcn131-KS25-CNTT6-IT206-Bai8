#include <stdio.h>
#include <stdlib.h>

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

/**
 * Tính GPA trung bình của danh sách sinh viên
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Số lượng sinh viên trong danh sách
 * @return GPA trung bình, hoặc -1.0 nếu danh sách rỗng (n <= 0)
 * 
 * Lưu ý:
 * - Hàm trả về -1.0 nếu danh sách rỗng (n <= 0) để báo lỗi
 * - Hàm tính tổng GPA của tất cả sinh viên rồi chia cho số lượng
 * - Nếu danh sách hợp lệ, hàm luôn trả về giá trị >= 0.0
 */
float calculateAverageGPA(Student students[], int n) {
    // Kiểm tra danh sách rỗng
    if (n <= 0) {
        return -1.0;  // Trả về -1.0 để báo danh sách rỗng
    }
    
    // Tính tổng GPA
    float sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    
    // Trả về GPA trung bình
    return sum / n;
}

// Hàm test tính GPA trung bình
void testAverageGPA(Student students[], int n, const char* testCase) {
    printf("\n=== Test Case: %s ===\n", testCase);
    
    if (n > 0) {
        printf("Danh sach sinh vien (%d sinh vien):\n", n);
        printHeader();
        for (int i = 0; i < n; i++) {
            printStudent(students[i]);
        }
        printFooter();
    } else {
        printf("Danh sach rong (n = %d)\n", n);
    }
    
    float avgGPA = calculateAverageGPA(students, n);
    
    if (avgGPA < 0) {
        printf("Ket qua: Khong the tinh GPA trung binh - Danh sach rong!\n");
    } else {
        printf("Ket qua: GPA trung binh = %.2f\n", avgGPA);
    }
}

int main() {
    // Khởi tạo 10 sinh viên với GPA khác nhau để kiểm thử
    Student students[] = {
        {1, "Nguyen Van A", 20, 3.50},
        {2, "Tran Thi B",   19, 3.80},
        {3, "Le Van C",     21, 2.95},
        {4, "Pham Thi D",   20, 3.75},
        {5, "Hoang Van E",  22, 3.20},
        {6, "Vu Thi F",     19, 4.00},
        {7, "Dao Van G",    21, 2.50},
        {8, "Bui Thi H",    20, 3.90},
        {9, "Dinh Van I",   22, 3.10},
        {10, "Ngo Thi K",   19, 2.85}
    };
    int n = 10;
    
    // Test Case 1: Danh sách có 10 sinh viên (danh sách đầy đủ)
    testAverageGPA(students, n, "Danh sach co 10 sinh vien");
    
    // Test Case 2: Danh sách rỗng (n = 0)
    Student emptyList[0];
    testAverageGPA(emptyList, 0, "Danh sach rong (n = 0)");
    
    // Test Case 3: Danh sách rỗng (n < 0)
    testAverageGPA(students, -1, "Danh sach rong (n < 0)");
    
    // Test Case 4: Danh sách có 1 sinh viên
    Student singleStudent[] = {{1, "Nguyen Van A", 20, 3.50}};
    testAverageGPA(singleStudent, 1, "Danh sach co 1 sinh vien");
    
    // Test Case 5: Danh sách có 3 sinh viên đầu tiên
    testAverageGPA(students, 3, "Danh sach co 3 sinh vien dau tien");
    
    // Test Case 6: Danh sách có 5 sinh viên đầu tiên
    testAverageGPA(students, 5, "Danh sach co 5 sinh vien dau tien");
    
    return 0;
}

