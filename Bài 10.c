#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ============================================================
// ĐỊNH NGHĨA CẤU TRÚC DỮ LIỆU
// ============================================================

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// ============================================================
// CÁC HÀM HỖ TRỢ (UTILITY FUNCTIONS)
// ============================================================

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

// Hàm tìm sinh viên theo ID (hỗ trợ cho các chức năng khác)
int findStudentById(Student students[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return i;  // Trả về vị trí tìm thấy
        }
    }
    return -1;  // Không tìm thấy
}

// ============================================================
// CHỨC NĂNG 1: NHẬP SINH VIÊN
// ============================================================

/**
 * CHỨC NĂNG 1: NHẬP SINH VIÊN
 * 
 * Mô tả:
 * - Cho phép người dùng nhập thông tin của một hoặc nhiều sinh viên từ bàn phím
 * - Người dùng nhập số lượng sinh viên muốn thêm, sau đó nhập thông tin từng sinh viên
 * - Thông tin bao gồm: ID, Tên, Tuổi, GPA
 * 
 * Quy trình:
 * 1. Yêu cầu người dùng nhập số lượng sinh viên (kiểm tra hợp lệ: 1-maxSize)
 * 2. Với mỗi sinh viên, yêu cầu nhập: ID, Tên, Tuổi, GPA
 * 3. Kiểm tra ID có trùng với danh sách hiện tại không
 * 4. Lưu thông tin vào mảng students và cập nhật số lượng n
 * 
 * Xử lý lỗi:
 * - Kiểm tra số lượng hợp lệ (1 đến maxSize)
 * - Kiểm tra ID không trùng
 * - Kiểm tra danh sách còn chỗ không
 */
void inputStudents(Student students[], int* n, int maxSize) {
    int count;
    
    printf("\n=== NHAP SINH VIEN ===\n");
    
    // Kiểm tra danh sách còn chỗ không
    if (*n >= maxSize) {
        printf("Loi: Danh sach da day! Khong the them sinh vien moi.\n");
        return;
    }
    
    // Nhập số lượng sinh viên muốn thêm
    int available = maxSize - *n;
    printf("So luong cho trong: %d\n", available);
    printf("Nhap so luong sinh vien muon them (1-%d): ", available);
    scanf("%d", &count);
    
    // Kiểm tra số lượng hợp lệ
    if (count < 1 || count > available) {
        printf("Loi: So luong khong hop le!\n");
        return;
    }
    
    // Nhập thông tin từng sinh viên
    for (int i = 0; i < count; i++) {
        printf("\nSinh vien thu %d:\n", i + 1);
        
        Student newStudent;
        
        // Nhập ID
        printf("ID: ");
        scanf("%d", &newStudent.id);
        
        // Kiểm tra ID trùng
        if (findStudentById(students, *n, newStudent.id) != -1) {
            printf("Loi: ID %d da ton tai! Bo qua sinh vien nay.\n", newStudent.id);
            continue;
        }
        
        // Nhập tên (dùng scanf để đơn giản, không có khoảng trắng)
        printf("Ten (khong co dau cach, vi du: Nguyen_Van_A): ");
        scanf("%49s", newStudent.name);
        
        // Nhập tuổi
        printf("Tuoi: ");
        scanf("%d", &newStudent.age);
        
        // Nhập GPA
        printf("GPA: ");
        scanf("%f", &newStudent.gpa);
        
        // Thêm vào danh sách
        students[*n] = newStudent;
        (*n)++;
        
        printf("Da them sinh vien ID=%d thanh cong!\n", newStudent.id);
    }
    
    printf("\nDa nhap xong %d sinh vien.\n", count);
}

// ============================================================
// CHỨC NĂNG 2: IN DANH SÁCH
// ============================================================

/**
 * CHỨC NĂNG 2: IN DANH SÁCH
 * 
 * Mô tả:
 * - Hiển thị toàn bộ danh sách sinh viên hiện có trong bộ nhớ
 * - Hiển thị dưới dạng bảng với các cột: ID, Name, Age, GPA
 * 
 * Quy trình:
 * 1. Kiểm tra danh sách có rỗng không
 * 2. In tiêu đề bảng
 * 3. Duyệt qua mảng và in từng sinh viên
 * 4. In chân bảng
 * 5. Hiển thị tổng số sinh viên
 * 
 * Xử lý lỗi:
 * - Kiểm tra danh sách rỗng (n = 0)
 */
void printStudentList(Student students[], int n) {
    printf("\n=== DANH SACH SINH VIEN ===\n");
    
    if (n == 0) {
        printf("Danh sach rong!\n");
        return;
    }
    
    printHeader();
    for (int i = 0; i < n; i++) {
        printStudent(students[i]);
    }
    printFooter();
    
    printf("Tong so sinh vien: %d\n", n);
}

// ============================================================
// CHỨC NĂNG 3: GHI FILE
// ============================================================

/**
 * CHỨC NĂNG 3: GHI FILE
 * 
 * Mô tả:
 * - Lưu toàn bộ danh sách sinh viên hiện tại vào file
 * - Định dạng file: CSV (ID,Name,Age,GPA)
 * - File mặc định: students.txt (có thể mở rộng để cho phép người dùng chọn tên file)
 * 
 * Quy trình:
 * 1. Mở file ở chế độ ghi ("w") - nếu file đã tồn tại sẽ ghi đè
 * 2. Kiểm tra mở file thành công
 * 3. Ghi dòng tiêu đề (header) vào file
 * 4. Duyệt qua danh sách và ghi từng sinh viên vào file dạng CSV
 * 5. Đóng file
 * 
 * Xử lý lỗi:
 * - Kiểm tra mở file thành công (file pointer != NULL)
 * - Kiểm tra danh sách có rỗng không (nếu rỗng vẫn ghi file nhưng chỉ có header)
 */
void saveToFile(Student students[], int n) {
    printf("\n=== GHI FILE ===\n");
    
    const char* filename = "students.txt";
    FILE *f = fopen(filename, "w");
    
    if (f == NULL) {
        printf("Loi: Khong the mo file '%s' de ghi!\n", filename);
        return;
    }
    
    // Ghi tiêu đề cột
    fprintf(f, "ID,Name,Age,GPA\n");
    
    // Ghi từng sinh viên
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d,%s,%d,%.2f\n",
                students[i].id,
                students[i].name,
                students[i].age,
                students[i].gpa);
    }
    
    fclose(f);
    printf("Da luu danh sach %d sinh vien vao file '%s'\n", n, filename);
}

// ============================================================
// CHỨC NĂNG 4: ĐỌC FILE
// ============================================================

/**
 * CHỨC NĂNG 4: ĐỌC FILE
 * 
 * Mô tả:
 * - Đọc danh sách sinh viên từ file vào bộ nhớ
 * - File mặc định: students.txt (định dạng CSV)
 * - Dữ liệu đọc được sẽ thay thế hoàn toàn danh sách hiện tại trong bộ nhớ
 * 
 * Quy trình:
 * 1. Mở file ở chế độ đọc ("r")
 * 2. Kiểm tra mở file thành công
 * 3. Đọc và bỏ qua dòng tiêu đề (header)
 * 4. Đọc từng dòng dữ liệu, parse CSV (ID,Name,Age,GPA)
 * 5. Lưu vào mảng students và đếm số lượng
 * 6. Đóng file
 * 7. Cập nhật số lượng n
 * 
 * Xử lý lỗi:
 * - Kiểm tra mở file thành công
 * - Kiểm tra định dạng dữ liệu (parse thành công 4 trường)
 * - Kiểm tra không vượt quá maxSize
 */
int readFromFile(Student students[], int maxSize) {
    printf("\n=== DOC FILE ===\n");
    
    const char* filename = "students.txt";
    FILE *f = fopen(filename, "r");
    
    if (f == NULL) {
        printf("Loi: Khong the mo file '%s' de doc!\n", filename);
        printf("Vui long kiem tra file co ton tai khong.\n");
        return 0;
    }
    
    char line[200];
    int count = 0;
    
    // Đọc và bỏ qua dòng tiêu đề
    if (fgets(line, sizeof(line), f) == NULL) {
        fclose(f);
        return 0;
    }
    
    // Đọc từng dòng dữ liệu
    while (fgets(line, sizeof(line), f) != NULL && count < maxSize) {
        // Bỏ qua dòng trống
        if (strlen(line) <= 1) continue;
        
        // Parse dòng CSV: ID,Name,Age,GPA
        char name[50];
        int id, age;
        float gpa;
        
        if (sscanf(line, "%d,%49[^,],%d,%f", &id, name, &age, &gpa) == 4) {
            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }
    
    fclose(f);
    printf("Da doc %d sinh vien tu file '%s'\n", count, filename);
    return count;
}

// ============================================================
// CHỨC NĂNG 5: TÌM KIẾM
// ============================================================

/**
 * CHỨC NĂNG 5: TÌM KIẾM
 * 
 * Mô tả:
 * - Tìm kiếm sinh viên trong danh sách dựa trên ID
 * - Hiển thị thông tin chi tiết của sinh viên nếu tìm thấy
 * 
 * Quy trình:
 * 1. Yêu cầu người dùng nhập ID cần tìm
 * 2. Duyệt qua danh sách để tìm sinh viên có ID trùng khớp
 * 3. Nếu tìm thấy: hiển thị thông tin trong bảng
 * 4. Nếu không tìm thấy: thông báo không tìm thấy
 * 
 * Xử lý lỗi:
 * - Kiểm tra ID hợp lệ (ID >= 0)
 * - Kiểm tra ID tồn tại trong danh sách
 */
void searchStudent(Student students[], int n) {
    printf("\n=== TIM KIEM SINH VIEN ===\n");
    
    if (n == 0) {
        printf("Danh sach rong! Khong co gi de tim kiem.\n");
        return;
    }
    
    int searchId;
    printf("Nhap ID can tim: ");
    scanf("%d", &searchId);
    
    // Kiểm tra ID hợp lệ
    if (searchId < 0) {
        printf("Loi: ID am khong hop le!\n");
        return;
    }
    
    // Tìm kiếm
    int index = findStudentById(students, n, searchId);
    
    if (index != -1) {
        printf("\nKet qua: Tim thay sinh vien!\n");
        printHeader();
        printStudent(students[index]);
        printFooter();
    } else {
        printf("\nKhong tim thay sinh vien co ID = %d\n", searchId);
    }
}

// ============================================================
// CHỨC NĂNG 6: SẮP XẾP
// ============================================================

/**
 * CHỨC NĂNG 6: SẮP XẾP
 * 
 * Mô tả:
 * - Sắp xếp danh sách sinh viên theo GPA giảm dần (từ cao xuống thấp)
 * - Sử dụng thuật toán Selection Sort
 * 
 * Quy trình:
 * 1. Duyệt qua danh sách từ đầu đến cuối
 * 2. Với mỗi vị trí i, tìm sinh viên có GPA lớn nhất trong đoạn [i, n-1]
 * 3. Hoán đổi sinh viên có GPA lớn nhất với sinh viên tại vị trí i
 * 4. Lặp lại cho đến khi sắp xếp xong
 * 
 * Lưu ý:
 * - Thuật toán Selection Sort có độ phức tạp O(n²)
 * - Sau khi sắp xếp, danh sách được sắp xếp tại chỗ (in-place)
 */
void sortByGPA(Student students[], int n) {
    printf("\n=== SAP XEP THEO GPA GIAM DAN ===\n");
    
    if (n <= 1) {
        printf("Danh sach co it hon 2 sinh vien, khong can sap xep.\n");
        return;
    }
    
    // Sử dụng Selection Sort
    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;
        
        // Tìm sinh viên có GPA lớn nhất trong đoạn [i, n-1]
        for (int j = i + 1; j < n; j++) {
            if (students[j].gpa > students[maxIndex].gpa) {
                maxIndex = j;
            }
        }
        
        // Hoán đổi
        if (maxIndex != i) {
            Student temp = students[i];
            students[i] = students[maxIndex];
            students[maxIndex] = temp;
        }
    }
    
    printf("Da sap xep xong! Danh sach da duoc sap xep theo GPA giam dan.\n");
    printStudentList(students, n);
}

// ============================================================
// CHỨC NĂNG 7: THÊM SINH VIÊN
// ============================================================

/**
 * CHỨC NĂNG 7: THÊM SINH VIÊN
 * 
 * Mô tả:
 * - Thêm một sinh viên mới vào cuối danh sách
 * - Chức năng này khác với "Nhập sinh viên" ở chỗ chỉ thêm 1 sinh viên tại một thời điểm
 * 
 * Quy trình:
 * 1. Yêu cầu người dùng nhập thông tin sinh viên mới (ID, Tên, Tuổi, GPA)
 * 2. Kiểm tra danh sách còn chỗ không
 * 3. Kiểm tra ID không trùng với danh sách hiện tại
 * 4. Thêm sinh viên vào cuối danh sách
 * 5. Cập nhật số lượng n
 * 
 * Xử lý lỗi:
 * - Kiểm tra danh sách đầy
 * - Kiểm tra ID trùng
 */
void addStudent(Student students[], int* n, int maxSize) {
    printf("\n=== THEM SINH VIEN ===\n");
    
    if (*n >= maxSize) {
        printf("Loi: Danh sach da day! Khong the them sinh vien moi.\n");
        return;
    }
    
    Student newStudent;
    
    // Nhập thông tin
    printf("ID: ");
    scanf("%d", &newStudent.id);
    
    // Kiểm tra ID trùng
    if (findStudentById(students, *n, newStudent.id) != -1) {
        printf("Loi: ID %d da ton tai trong danh sach!\n", newStudent.id);
        return;
    }
    
    printf("Ten (khong co dau cach): ");
    scanf("%49s", newStudent.name);
    
    printf("Tuoi: ");
    scanf("%d", &newStudent.age);
    
    printf("GPA: ");
    scanf("%f", &newStudent.gpa);
    
    // Thêm vào danh sách
    students[*n] = newStudent;
    (*n)++;
    
    printf("Da them sinh vien thanh cong: ID=%d, Ten=%s\n", newStudent.id, newStudent.name);
}

// ============================================================
// CHỨC NĂNG 8: XÓA SINH VIÊN
// ============================================================

/**
 * CHỨC NĂNG 8: XÓA SINH VIÊN
 * 
 * Mô tả:
 * - Xóa một sinh viên khỏi danh sách dựa trên ID
 * - Sau khi xóa, các sinh viên phía sau sẽ được dịch chuyển lên để lấp chỗ trống
 * 
 * Quy trình:
 * 1. Yêu cầu người dùng nhập ID của sinh viên cần xóa
 * 2. Tìm vị trí của sinh viên có ID đó trong danh sách
 * 3. Nếu tìm thấy: dịch chuyển tất cả sinh viên phía sau lên 1 vị trí
 * 4. Giảm số lượng n đi 1
 * 5. Nếu không tìm thấy: thông báo lỗi
 * 
 * Xử lý lỗi:
 * - Kiểm tra danh sách rỗng
 * - Kiểm tra ID tồn tại
 */
void deleteStudent(Student students[], int* n) {
    printf("\n=== XOA SINH VIEN ===\n");
    
    if (*n == 0) {
        printf("Danh sach rong! Khong co sinh vien de xoa.\n");
        return;
    }
    
    int id;
    printf("Nhap ID sinh vien can xoa: ");
    scanf("%d", &id);
    
    // Tìm vị trí
    int index = findStudentById(students, *n, id);
    
    if (index == -1) {
        printf("Loi: Khong tim thay sinh vien co ID=%d trong danh sach!\n", id);
        return;
    }
    
    // Lưu thông tin sinh viên sắp bị xóa
    Student deleted = students[index];
    
    // Dịch chuyển các phần tử phía sau lên
    for (int i = index; i < *n - 1; i++) {
        students[i] = students[i + 1];
    }
    
    // Giảm số lượng
    (*n)--;
    
    printf("Da xoa sinh vien thanh cong: ID=%d, Ten=%s\n", deleted.id, deleted.name);
}

// ============================================================
// CHỨC NĂNG MENU
// ============================================================

/**
 * Hàm hiển thị menu chính
 */
void displayMenu() {
    printf("\n");
    printf("=====================================\n");
    printf("          Student Manager\n");
    printf("=====================================\n");
    printf("1. Nhap sinh vien\n");
    printf("2. In danh sach\n");
    printf("3. Ghi file\n");
    printf("4. Doc file\n");
    printf("5. Tim kiem\n");
    printf("6. Sap xep\n");
    printf("7. Them sinh vien\n");
    printf("8. Xoa sinh viên\n");
    printf("0. Thoat\n");
    printf("=====================================\n");
    printf("Chon chuc nang: ");
}

// ============================================================
// HÀM MAIN - LUỒNG CHẠY CHƯƠNG TRÌNH
// ============================================================

/**
 * LUỒNG CHẠY CHƯƠNG TRÌNH (PROGRAM EXECUTION FLOW):
 * 
 * BƯỚC 1: KHỞI TẠO
 * - Khai báo mảng students để lưu danh sách sinh viên (tối đa 100)
 * - Khởi tạo 10 sinh viên giả lập để test
 * - Khởi tạo biến n = 10 (số lượng sinh viên hiện tại)
 * - Khai báo biến choice để lưu lựa chọn của người dùng
 * 
 * BƯỚC 2: VÒNG LẶP MENU CHÍNH (do-while)
 * - Hiển thị menu với 8 chức năng + tùy chọn thoát (0)
 * - Đọc lựa chọn từ người dùng
 * - Sử dụng switch-case để xử lý từng chức năng:
 *   * Case 1: Gọi hàm inputStudents() - Nhập nhiều sinh viên
 *   * Case 2: Gọi hàm printStudentList() - In danh sách
 *   * Case 3: Gọi hàm saveToFile() - Lưu vào file
 *   * Case 4: Gọi hàm readFromFile() - Đọc từ file (cập nhật n)
 *   * Case 5: Gọi hàm searchStudent() - Tìm kiếm theo ID
 *   * Case 6: Gọi hàm sortByGPA() - Sắp xếp theo GPA
 *   * Case 7: Gọi hàm addStudent() - Thêm 1 sinh viên
 *   * Case 8: Gọi hàm deleteStudent() - Xóa 1 sinh viên
 *   * Case 0: Thoát chương trình
 *   * Default: Thông báo lựa chọn không hợp lệ
 * - Lặp lại cho đến khi người dùng chọn 0 (thoát)
 * 
 * BƯỚC 3: KẾT THÚC
 * - In thông báo cảm ơn
 * - Return 0 để kết thúc chương trình
 * 
 * ĐIỂM ĐẶC BIỆT:
 * - Tất cả các hàm đều làm việc với cùng một mảng students[]
 * - Biến n được truyền bằng con trỏ (&n) khi cần thay đổi (thêm, xóa, đọc file)
 * - Menu lặp lại liên tục, cho phép người dùng thực hiện nhiều thao tác
 * - Dữ liệu chỉ tồn tại trong bộ nhớ, muốn lưu lâu dài phải ghi file
 */
int main() {
    // BƯỚC 1: KHỞI TẠO
    Student students[100];  // Mảng lưu danh sách sinh viên (tối đa 100)
    int n = 10;              // Số lượng sinh viên hiện tại
    
    // Khởi tạo 10 sinh viên giả lập để test
    students[0] = (Student){1, "Nguyen_Van_A", 20, 8.0};
    students[1] = (Student){2, "Tran_Thi_B", 21, 7.5};
    students[2] = (Student){3, "Le_Van_C", 19, 9.0};
    students[3] = (Student){4, "Pham_Thi_D", 22, 6.5};
    students[4] = (Student){5, "Hoang_Van_E", 20, 8.5};
    students[5] = (Student){6, "Vu_Thi_F", 19, 7.8};
    students[6] = (Student){7, "Dao_Van_G", 21, 9.2};
    students[7] = (Student){8, "Bui_Thi_H", 20, 6.0};
    students[8] = (Student){9, "Dinh_Van_I", 22, 8.3};
    students[9] = (Student){10, "Ngo_Thi_K", 19, 7.2};
    
    int choice;  // Biến lưu lựa chọn của người dùng
    
    // BƯỚC 2: VÒNG LẶP MENU CHÍNH
    do {
        displayMenu();  // Hiển thị menu
        scanf("%d", &choice);  // Đọc lựa chọn
        
        // Xử lý từng chức năng dựa trên lựa chọn
        switch (choice) {
            case 1:
                // CHỨC NĂNG 1: Nhập sinh viên (nhiều sinh viên)
                inputStudents(students, &n, 100);
                break;
                
            case 2:
                // CHỨC NĂNG 2: In danh sách sinh viên
                printStudentList(students, n);
                break;
                
            case 3:
                // CHỨC NĂNG 3: Ghi danh sách vào file
                saveToFile(students, n);
                break;
                
            case 4:
                // CHỨC NĂNG 4: Đọc danh sách từ file (thay thế danh sách hiện tại)
                n = readFromFile(students, 100);
                break;
                
            case 5:
                // CHỨC NĂNG 5: Tìm kiếm sinh viên theo ID
                searchStudent(students, n);
                break;
                
            case 6:
                // CHỨC NĂNG 6: Sắp xếp danh sách theo GPA giảm dần
                sortByGPA(students, n);
                break;
                
            case 7:
                // CHỨC NĂNG 7: Thêm một sinh viên mới
                addStudent(students, &n, 100);
                break;
                
            case 8:
                // CHỨC NĂNG 8: Xóa một sinh viên theo ID
                deleteStudent(students, &n);
                break;
                
            case 0:
                // Thoát chương trình
                printf("\nCam on ban da su dung Student Manager!\n");
                printf("Hen gap lai!\n");
                break;
                
            default:
                // Lựa chọn không hợp lệ
                printf("\nLua chon khong hop le! Vui long chon lai.\n");
                break;
        }
        
        // Nếu không phải là lựa chọn 0, chờ người dùng nhấn Enter để tiếp tục
        if (choice != 0) {
            printf("\nNhan Enter de tiep tuc...");
            getchar();  // Đọc ký tự xuống dòng còn lại
            getchar();  // Đợi người dùng nhấn Enter
        }
        
    } while (choice != 0);  // Lặp lại cho đến khi chọn 0
    
    // BƯỚC 3: KẾT THÚC
    return 0;
}

