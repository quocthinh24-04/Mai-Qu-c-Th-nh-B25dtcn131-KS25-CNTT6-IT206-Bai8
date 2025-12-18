#include <stdio.h>
#include <string.h>

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm in 1 sinh viên (định dạng đơn giản)
void printStudent(Student s) {
    printf("%d %s %d %.1f\n", s.id, s.name, s.age, s.gpa);
}

// Hàm in danh sách sinh viên
void printStudentList(Student students[], int n) {
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
}

// Hàm kiểm tra ID đã tồn tại chưa
int findStudentById(Student students[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return i;  // Trả về vị trí tìm thấy
        }
    }
    return -1;  // Không tìm thấy
}

/**
 * Thêm sinh viên mới vào danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Con trỏ đến số lượng sinh viên hiện tại (sẽ được cập nhật nếu thêm thành công)
 * @param maxSize Kích thước tối đa của mảng (để tránh tràn mảng)
 * @param newStudent Thông tin sinh viên mới cần thêm
 * @return 1 nếu thêm thành công, 0 nếu thất bại
 * 
 * MÔ TẢ CHỨC NĂNG:
 * - Hàm này cho phép thêm một sinh viên mới vào cuối danh sách
 * - Trước khi thêm, hàm sẽ kiểm tra các điều kiện:
 *   1. Danh sách có còn chỗ không (n < maxSize)
 *   2. ID của sinh viên mới có bị trùng với ID đã có trong danh sách không
 * 
 * CÁC TRƯỜNG HỢP XỬ LÝ:
 * - THÀNH CÔNG: Nếu danh sách còn chỗ và ID không trùng → Thêm sinh viên vào cuối danh sách
 * - THẤT BẠI - Danh sách đầy: Nếu n >= maxSize → Không thể thêm, trả về 0
 * - THẤT BẠI - ID trùng: Nếu ID đã tồn tại trong danh sách → Không thể thêm, trả về 0
 * 
 * VÍ DỤ:
 * - Danh sách hiện tại: [ID=1, ID=2, ID=3], n=3
 * - Thêm sinh viên ID=4 → THÀNH CÔNG → Danh sách: [ID=1, ID=2, ID=3, ID=4], n=4
 * - Thêm sinh viên ID=2 → THẤT BẠI (ID trùng) → Danh sách không đổi, n=3
 * 
 * LƯU Ý:
 * - Hàm sử dụng con trỏ cho tham số n để có thể cập nhật số lượng sinh viên
 * - Hàm không tự động sắp xếp lại danh sách sau khi thêm
 */
int addStudent(Student students[], int* n, int maxSize, Student newStudent) {
    // Kiểm tra danh sách có còn chỗ không
    if (*n >= maxSize) {
        printf("Loi: Danh sach da day! Khong the them sinh vien moi.\n");
        return 0;  // Thất bại - danh sách đầy
    }
    
    // Kiểm tra ID có bị trùng không
    int existingIndex = findStudentById(students, *n, newStudent.id);
    if (existingIndex != -1) {
        printf("Loi: ID %d da ton tai trong danh sach! Khong the them sinh vien trung ID.\n", newStudent.id);
        return 0;  // Thất bại - ID trùng
    }
    
    // Thêm sinh viên mới vào cuối danh sách
    students[*n] = newStudent;
    (*n)++;  // Tăng số lượng sinh viên lên 1
    
    printf("Da them sinh vien thanh cong: ID=%d, Ten=%s\n", newStudent.id, newStudent.name);
    return 1;  // Thành công
}

/**
 * Xóa sinh viên theo ID khỏi danh sách
 * 
 * @param students Mảng chứa danh sách sinh viên
 * @param n Con trỏ đến số lượng sinh viên hiện tại (sẽ được cập nhật nếu xóa thành công)
 * @param id ID của sinh viên cần xóa
 * @return 1 nếu xóa thành công, 0 nếu thất bại
 * 
 * MÔ TẢ CHỨC NĂNG:
 * - Hàm này cho phép xóa một sinh viên khỏi danh sách dựa trên ID
 * - Sau khi xóa, các sinh viên phía sau sẽ được dịch chuyển lên để lấp chỗ trống
 * 
 * CÁC TRƯỜNG HỢP XỬ LÝ:
 * - THÀNH CÔNG: Nếu tìm thấy ID trong danh sách → Xóa sinh viên và cập nhật danh sách
 * - THẤT BẠI - ID không tồn tại: Nếu không tìm thấy ID → Không thể xóa, trả về 0
 * - THẤT BẠI - Danh sách rỗng: Nếu n <= 0 → Không có gì để xóa, trả về 0
 * 
 * CÁCH XÓA:
 * - Tìm vị trí của sinh viên có ID cần xóa
 * - Dịch chuyển tất cả các sinh viên phía sau lên 1 vị trí (ghi đè lên sinh viên bị xóa)
 * - Giảm số lượng sinh viên đi 1
 * 
 * VÍ DỤ:
 * - Danh sách ban đầu: [ID=1, ID=2, ID=3], n=3
 * - Xóa ID=2 → THÀNH CÔNG → Danh sách: [ID=1, ID=3], n=2
 * - Xóa ID=5 → THẤT BẠI (ID không tồn tại) → Danh sách không đổi, n=3
 * 
 * LƯU Ý:
 * - Hàm sử dụng con trỏ cho tham số n để có thể cập nhật số lượng sinh viên
 * - Sau khi xóa, thứ tự của các sinh viên còn lại vẫn được giữ nguyên (chỉ bị dịch chuyển)
 */
int deleteStudentById(Student students[], int* n, int id) {
    // Kiểm tra danh sách có rỗng không
    if (*n <= 0) {
        printf("Loi: Danh sach rong! Khong co sinh vien de xoa.\n");
        return 0;  // Thất bại - danh sách rỗng
    }
    
    // Tìm vị trí của sinh viên có ID cần xóa
    int indexToDelete = findStudentById(students, *n, id);
    
    // Kiểm tra có tìm thấy ID không
    if (indexToDelete == -1) {
        printf("Loi: Khong tim thay sinh vien co ID=%d trong danh sach! Khong the xoa.\n", id);
        return 0;  // Thất bại - ID không tồn tại
    }
    
    // Lưu thông tin sinh viên sắp bị xóa để hiển thị
    Student deletedStudent = students[indexToDelete];
    
    // Dịch chuyển tất cả các sinh viên phía sau lên 1 vị trí
    // Bắt đầu từ vị trí cần xóa, ghi đè bằng phần tử tiếp theo
    for (int i = indexToDelete; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }
    
    // Giảm số lượng sinh viên đi 1
    (*n)--;
    
    printf("Da xoa sinh vien thanh cong: ID=%d, Ten=%s\n", deletedStudent.id, deletedStudent.name);
    return 1;  // Thành công
}

// Hàm test thêm sinh viên
void testAddStudent(Student students[], int* n, int maxSize, Student newStudent, const char* testCase) {
    printf("\n=== Test Case: %s ===\n", testCase);
    printf("Thu them sinh vien: ID=%d, Ten=%s, Tuoi=%d, GPA=%.1f\n", 
           newStudent.id, newStudent.name, newStudent.age, newStudent.gpa);
    
    int oldN = *n;
    int result = addStudent(students, n, maxSize, newStudent);
    
    if (result) {
        printf("Ket qua: Them thanh cong! So luong sinh vien: %d -> %d\n", oldN, *n);
    } else {
        printf("Ket qua: Them that bai! So luong sinh vien giu nguyen: %d\n", *n);
    }
}

// Hàm test xóa sinh viên
void testDeleteStudent(Student students[], int* n, int id, const char* testCase) {
    printf("\n=== Test Case: %s ===\n", testCase);
    printf("Thu xoa sinh vien co ID=%d\n", id);
    
    int oldN = *n;
    int result = deleteStudentById(students, n, id);
    
    if (result) {
        printf("Ket qua: Xoa thanh cong! So luong sinh vien: %d -> %d\n", oldN, *n);
    } else {
        printf("Ket qua: Xoa that bai! So luong sinh vien giu nguyen: %d\n", *n);
    }
}

int main() {
    // Khởi tạo danh sách sinh viên ban đầu (3 sinh viên như trong ví dụ)
    Student students[100];
    int n = 3;
    
    // Danh sách ban đầu: ID=1, ID=2, ID=3
    students[0] = (Student){1, "An", 20, 8.0};
    students[1] = (Student){2, "Binh", 21, 7.5};
    students[2] = (Student){3, "Chi", 19, 9.0};
    
    printf("=== DANH SACH SINH VIEN BAN DAU ===\n");
    printStudentList(students, n);
    
    // Test Case 1: Thêm sinh viên mới thành công (ID=4)
    Student newStudent1 = {4, "Dung", 22, 6.5};
    testAddStudent(students, &n, 100, newStudent1, "Them sinh vien moi (ID=4)");
    
    // Test Case 2: Thêm sinh viên trùng ID (ID=2 đã tồn tại)
    Student newStudent2 = {2, "Tuan", 23, 7.0};
    testAddStudent(students, &n, 100, newStudent2, "Them sinh vien trung ID (ID=2)");
    
    // Test Case 3: Xóa sinh viên thành công (ID=2)
    testDeleteStudent(students, &n, 2, "Xoa sinh vien ton tai (ID=2)");
    
    // Test Case 4: Xóa sinh viên không tồn tại (ID=99)
    testDeleteStudent(students, &n, 99, "Xoa sinh vien khong ton tai (ID=99)");
    
    // Test Case 5: Thêm sinh viên khác (ID=5)
    Student newStudent3 = {5, "Em", 20, 8.5};
    testAddStudent(students, &n, 100, newStudent3, "Them sinh vien moi sau khi xoa (ID=5)");
    
    // Hiển thị danh sách sau khi chỉnh sửa
    printf("\n=== DANH SACH SAU KHI CHINH SUA ===\n");
    printStudentList(students, n);
    
    // Test Case bổ sung: Thêm lại ID đã bị xóa (ID=2)
    Student newStudent4 = {2, "BinhMoi", 24, 7.2};
    testAddStudent(students, &n, 100, newStudent4, "Them lai ID da bi xoa (ID=2)");
    
    // Hiển thị danh sách cuối cùng
    printf("\n=== DANH SACH CUOI CUNG ===\n");
    printStudentList(students, n);
    
    return 0;
}

