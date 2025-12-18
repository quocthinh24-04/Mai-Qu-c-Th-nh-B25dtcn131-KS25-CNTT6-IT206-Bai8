#include <stdio.h>
#include <string.h>

// Định nghĩa cấu trúc Student
typedef struct {
    int id;
    char name[50];
    int age;
    float gpa;
} Student;

// Hàm in 1 sinh viên theo định dạng: ID Name Age GPA
void printStudent(Student s) {
    printf("%d %s %d %.1f\n", s.id, s.name, s.age, s.gpa);
}

/**
 * Đọc dữ liệu sinh viên từ file
 * 
 * BƯỚC 1: XỬ LÝ TÊN FILE
 * - Nhận tên file từ người dùng hoặc tham số
 * - Tên file có thể là: classA.txt, classB.txt, classC.txt, hoặc bất kỳ file nào
 * - Cần đảm bảo tên file hợp lệ (không chứa ký tự đặc biệt nguy hiểm)
 * 
 * BƯỚC 2: MỞ FILE
 * - Sử dụng hàm fopen() với chế độ "r" (read)
 * - Kiểm tra NULL để đảm bảo file tồn tại và có thể mở được
 * - Xử lý lỗi nếu không mở được file (file không tồn tại, không có quyền đọc, v.v.)
 * 
 * BƯỚC 3: ĐỌC DỮ LIỆU
 * - Đọc từng dòng trong file sử dụng fgets()
 * - Mỗi dòng có định dạng: ID Name Age GPA (cách nhau bởi khoảng trắng)
 * - Sử dụng sscanf() để parse dữ liệu từ chuỗi
 * - Lưu dữ liệu vào mảng Student
 * - Đếm số lượng sinh viên đọc được
 * 
 * BƯỚC 4: XỬ LÝ LỖI VÀ ĐÓNG FILE
 * - Kiểm tra lỗi khi đọc (file rỗng, định dạng sai, v.v.)
 * - Luôn đóng file bằng fclose() sau khi đọc xong
 * - Trả về số lượng sinh viên đọc được (0 nếu lỗi)
 * 
 * BƯỚC 5: XỬ LÝ NHIỀU FILE
 * - Chương trình có thể đọc nhiều file khác nhau (classA.txt, classB.txt, ...)
 * - Mỗi lần gọi hàm là một file riêng biệt
 * - Người dùng nhập tên file để chọn file cần đọc
 * - Hàm này xử lý một file duy nhất, việc chọn file nào được thực hiện ở main()
 * 
 * @param filename Tên file cần đọc (ví dụ: "classA.txt", "classB.txt")
 * @param students Mảng để lưu danh sách sinh viên đọc được
 * @param maxSize Kích thước tối đa của mảng (để tránh tràn mảng)
 * @return Số lượng sinh viên đọc được từ file, hoặc 0 nếu có lỗi
 */
int readFromFile(const char* filename, Student students[], int maxSize) {
    // BƯỚC 2: MỞ FILE
    // Mở file với chế độ đọc ("r")
    FILE *f = fopen(filename, "r");
    
    // Kiểm tra xem có mở được file không
    // Nếu f == NULL, nghĩa là file không tồn tại hoặc không có quyền truy cập
    if (f == NULL) {
        printf("Loi: Khong the mo file '%s' de doc!\n", filename);
        printf("Vui long kiem tra:\n");
        printf("  - Ten file co chinh xac khong?\n");
        printf("  - File co ton tai trong thu muc hien tai khong?\n");
        printf("  - Ban co quyen doc file khong?\n");
        return 0;  // Trả về 0 để báo lỗi
    }
    
    // BƯỚC 3: ĐỌC DỮ LIỆU
    char line[200];  // Buffer để đọc từng dòng (tối đa 200 ký tự)
    int count = 0;   // Đếm số sinh viên đọc được
    
    // Đọc từng dòng trong file cho đến khi hết file hoặc đạt maxSize
    // fgets() trả về NULL khi hết file hoặc có lỗi
    while (fgets(line, sizeof(line), f) != NULL && count < maxSize) {
        // Loại bỏ ký tự xuống dòng ở cuối (nếu có)
        // fgets() sẽ giữ lại ký tự '\n' nếu có
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';  // Xóa ký tự '\n'
        }
        
        // Bỏ qua dòng trống (sau khi đã xóa '\n')
        if (strlen(line) == 0) {
            continue;
        }
        
        // Parse dòng dữ liệu theo định dạng: ID Name Age GPA
        // Sử dụng sscanf() để đọc các giá trị từ chuỗi
        // %49s để giới hạn tên không quá 49 ký tự (để tránh buffer overflow)
        int id, age;
        float gpa;
        char name[50];
        
        // sscanf() trả về số lượng biến được đọc thành công
        // Nếu đọc đủ 4 giá trị (id, name, age, gpa) thì thành công
        if (sscanf(line, "%d %49s %d %f", &id, name, &age, &gpa) == 4) {
            // Lưu thông tin sinh viên vào mảng
            students[count].id = id;
            strcpy(students[count].name, name);  // Copy tên vào cấu trúc
            students[count].age = age;
            students[count].gpa = gpa;
            count++;  // Tăng số lượng sinh viên đã đọc
        } else {
            // Nếu không parse được, có thể là dòng định dạng sai
            // Nhưng chúng ta sẽ bỏ qua và tiếp tục đọc dòng tiếp theo
            printf("Canh bao: Dinh dang dong khong hop le, bo qua: %s\n", line);
        }
    }
    
    // BƯỚC 4: ĐÓNG FILE
    // Luôn đóng file sau khi đọc xong để giải phóng tài nguyên
    fclose(f);
    
    // Trả về số lượng sinh viên đọc được
    return count;
}

/**
 * Xác định tên lớp từ tên file
 * Ví dụ: "classA.txt" -> "A", "classB.txt" -> "B"
 * 
 * BƯỚC XỬ LÝ:
 * - Kiểm tra tên file có chứa "class" không
 * - Lấy ký tự sau "class" (chữ cái lớp)
 * - Xử lý trường hợp tên file không đúng định dạng
 * 
 * @param filename Tên file (ví dụ: "classA.txt")
 * @param className Buffer để lưu tên lớp (ví dụ: "A")
 * @param size Kích thước buffer
 */
void extractClassName(const char* filename, char* className, int size) {
    // Tìm vị trí của "class" trong tên file
    const char* pos = strstr(filename, "class");
    
    if (pos != NULL && strlen(pos) > 5) {
        // Lấy ký tự sau "class" (bỏ qua "class" = 5 ký tự)
        // Ví dụ: "classA.txt" -> lấy ký tự tại vị trí 5 (ký tự 'A')
        char classLetter = pos[5];
        
        // Kiểm tra xem có phải chữ cái không
        if ((classLetter >= 'A' && classLetter <= 'Z') || 
            (classLetter >= 'a' && classLetter <= 'z')) {
            className[0] = classLetter;
            className[1] = '\0';
            return;
        }
    }
    
    // Nếu không tìm được, dùng tên file (bỏ phần mở rộng)
    strncpy(className, filename, size - 1);
    className[size - 1] = '\0';
    
    // Xóa phần mở rộng .txt nếu có
    char* dot = strrchr(className, '.');
    if (dot != NULL) {
        *dot = '\0';
    }
}

int main() {
    Student students[100];  // Mảng lưu danh sách sinh viên (tối đa 100)
    char filename[100];     // Buffer để lưu tên file người dùng nhập
    char className[10];     // Tên lớp (A, B, C, ...)
    int n;                  // Số lượng sinh viên đọc được
    
    // BƯỚC 1: XỬ LÝ TÊN FILE - Người dùng nhập tên file
    printf("Nhap ten file: ");
    
    // Đọc tên file từ người dùng
    // Sử dụng fgets() để đọc cả dòng (bao gồm khoảng trắng nếu có)
    // Sau đó loại bỏ ký tự xuống dòng ở cuối
    if (fgets(filename, sizeof(filename), stdin) != NULL) {
        // Xóa ký tự xuống dòng
        size_t len = strlen(filename);
        if (len > 0 && filename[len - 1] == '\n') {
            filename[len - 1] = '\0';
        }
    } else {
        printf("Loi: Khong the doc ten file!\n");
        return 1;
    }
    
    // Bỏ qua khoảng trắng ở đầu và cuối tên file
    // (trim whitespace - người dùng có thể nhập thừa khoảng trắng)
    // Có thể bỏ qua bước này nếu chắc chắn người dùng nhập đúng
    
    // BƯỚC 2-5: ĐỌC DỮ LIỆU TỪ FILE
    // Gọi hàm readFromFile() với tên file người dùng đã nhập
    // Hàm này sẽ xử lý tất cả các bước: mở file, đọc dữ liệu, đóng file
    n = readFromFile(filename, students, 100);
    
    // Kiểm tra kết quả đọc file
    if (n > 0) {
        // Đọc thành công - hiển thị danh sách sinh viên
        
        // Xác định tên lớp từ tên file để hiển thị
        extractClassName(filename, className, sizeof(className));
        
        // Hiển thị tiêu đề với tên lớp
        printf("\nDanh sach sinh vien lop %s:\n", className);
        
        // In từng sinh viên
        for (int i = 0; i < n; i++) {
            printStudent(students[i]);
        }
        
        // Thống kê
        printf("\nTong so sinh vien: %d\n", n);
    } else {
        // Đọc thất bại hoặc file rỗng
        printf("\nKhong co du lieu trong file hoac file khong ton tai!\n");
        printf("Cac file co san: classA.txt, classB.txt, classC.txt\n");
    }
    
    return 0;
}

