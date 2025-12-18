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
 * Tìm kiếm sinh viên theo ID trong danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Số lượng sinh viên trong danh sách
 * @param searchId ID cần tìm kiếm
 * @return Con trỏ đến sinh viên tìm được, hoặc NULL nếu không tìm thấy hoặc ID không hợp lệ
 * 
 * Lưu ý:
 * - Hàm trả về NULL nếu searchId < 0 (ID âm không hợp lệ)
 * - Hàm trả về NULL nếu không tìm thấy sinh viên có ID trùng khớp
 * - Hàm trả về con trỏ đến sinh viên đầu tiên có ID trùng khớp nếu tìm thấy
 */
Student* searchStudentById(Student students[], int n, int searchId) {
    // Kiểm tra ID không hợp lệ (ID âm)
    if (searchId < 0) {
        return NULL;
    }
    
    // Duyệt qua danh sách để tìm sinh viên có ID trùng khớp
    for (int i = 0; i < n; i++) {
        if (students[i].id == searchId) {
            return &students[i];  // Trả về địa chỉ của sinh viên tìm được
        }
    }
    
    // Không tìm thấy
    return NULL;
}

// Hàm test tìm kiếm sinh viên
void testSearchStudent(Student students[], int n, int testId, const char* testCase) {
    printf("\n=== Test Case: %s (ID = %d) ===\n", testCase, testId);
    
    Student* found = searchStudentById(students, n, testId);
    
    if (found != NULL) {
        printf("Ket qua: Tim thay sinh vien!\n");
        printHeader();
        printStudent(*found);
        printFooter();
    } else {
        printf("Ket qua: Khong tim thay sinh vien co ID = %d\n", testId);
        if (testId < 0) {
            printf("Ly do: ID am khong hop le\n");
        } else {
            printf("Ly do: ID khong ton tai trong danh sach\n");
        }
    }
}

int main() {
    // Khởi tạo danh sách sinh viên
    Student students[] = {
        {1, "Nguyen Van A", 20, 3.50},
        {2, "Tran Thi B",   19, 3.80},
        {3, "Le Van C",     21, 2.95},
        {5, "Pham Thi D",   20, 3.75},
        {10, "Hoang Van E", 22, 3.20}
    };
    int n = 5;
    int choice;
    int searchId;
    
    do {
        // In menu
        printf("\n=== STUDENT MANAGER ===\n");
        printf("1. Hien thi danh sach sinh vien\n");
        printf("2. Tim kiem sinh vien theo ID\n");
        printf("3. Chay test cases\n");
        printf("0. Thoat chuong trinh\n");
        printf("Lua chon cua ban: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                // In danh sách sinh viên hiện có
                printf("\n=== DANH SACH SINH VIEN ===\n");
                printHeader();
                for (int i = 0; i < n; i++) {
                    printStudent(students[i]);
                }
                printFooter();
                break;
                
            case 2:
                // Tìm kiếm sinh viên theo ID
                printf("\nNhap ID can tim: ");
                scanf("%d", &searchId);
                
                Student* found = searchStudentById(students, n, searchId);
                
                if (found != NULL) {
                    printf("\nKet qua: Tim thay sinh vien!\n");
                    printHeader();
                    printStudent(*found);
                    printFooter();
                } else {
                    printf("\nKet qua: Khong tim thay sinh vien co ID = %d\n", searchId);
                    if (searchId < 0) {
                        printf("Ly do: ID am khong hop le\n");
                    } else {
                        printf("Ly do: ID khong ton tai trong danh sach\n");
                    }
                }
                break;
                
            case 3:
                // Chạy test cases
                printf("\n=== CHAY TEST CASES ===\n");
                
                // Test Case 1: ID tồn tại (ID = 2)
                testSearchStudent(students, n, 2, "ID ton tai");
                
                // Test Case 2: ID không tồn tại (ID = 99)
                testSearchStudent(students, n, 99, "ID khong ton tai");
                
                // Test Case 3: ID âm (ID = -1)
                testSearchStudent(students, n, -1, "ID am");
                
                // Test Case bổ sung: ID = 0 (không tồn tại)
                testSearchStudent(students, n, 0, "ID = 0 (khong ton tai)");
                
                // Test Case bổ sung: ID tồn tại (ID = 10)
                testSearchStudent(students, n, 10, "ID ton tai (ID lon)");
                break;
                
            case 0:
                printf("\nCam on ban da su dung chuong trinh!\n");
                break;
                
            default:
                printf("\nLua chon khong hop le! Vui long chon lai.\n");
                break;
        }
    } while (choice != 0);
    
    return 0;
}

