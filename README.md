# CHRONOS - C++ Task Management System

Dự án Quản lý Công việc viết bằng C++ (BTL C++) hỗ trợ quản lý dự án, công việc, mức độ ưu tiên, hạn chót, hoàn tác (Undo) và hiển thị tối ưu.

Tài liệu này ghi chú chi tiết sự khác biệt về tính năng và kiến trúc giữa nhánh `main` (phiên bản cũ, gộp file) và nhánh `feat/thanhNha` (phiên bản tối ưu hóa).

---

## So sánh Nhánh `feat/thanhNha` vs Nhánh `main`

Dưới đây là bảng tổng hợp so sánh các thay đổi lớn giữa hai nhánh:

| Tính năng / Đặc điểm | Nhánh gốc (`main`) | Nhánh phát triển (`feat/thanhNha`) |
| :--- | :--- | :--- |
| **Kiến trúc mã nguồn** | Toàn bộ chương trình (hơn 400 dòng) nằm trong một tệp duy nhất `baitaplon.cpp`. Khó quản lý, dễ xảy ra xung đột khi làm việc nhóm. | Tách thành các mô-đun lớp độc lập:<br>- `Date.h` / `Date.cpp`<br>- `Task.h` / `Task.cpp`<br>- `Project.h` / `Project.cpp`<br>- `main.cpp` (điểm khởi chạy CLI). |
| **Hiển thị danh sách** | Dạng khối văn bản riêng lẻ cho mỗi công việc. Gây tốn diện tích terminal, khó so sánh và theo dõi. | Tối ưu hiển thị dạng **Bảng (Table)** căn lề đẹp mắt, thẳng cột chuyên nghiệp bằng cách sử dụng thư viện `<iomanip>`. |
| **Phân trang (Pagination)**| Không hỗ trợ. Nếu danh sách công việc lớn (ví dụ sau khi thêm 10,000 task kiểm thử), màn hình terminal sẽ trôi qua mất kiểm soát. | Hỗ trợ phân trang trực quan (mặc định 5 task/trang) với phím điều hướng `n` (trang tiếp) và `p` (trang trước). |
| **Lọc công việc** | Không hỗ trợ bộ lọc. | Thêm bộ lọc hiển thị **Top 10 Deadline sắp tới** (sắp xếp tăng dần theo hạn chót gần nhất của các task) kèm theo ID gốc. |
| **Validate ngày tháng** | Không kiểm tra tính hợp lệ. Cho phép tạo ngày vô lý như ngày `31/02` hay ngày âm. | Kiểm tra tính hợp lệ lịch thực tế (`Date::isValidDate`). Bắt buộc tháng `1-12`, ngày tương thích với từng tháng và kiểm tra năm nhuận cho tháng 2. |
| **Validate độ ưu tiên** | Chỉ yêu cầu nhập từ 1-10 trên giao diện nhưng không kiểm tra ở logic. Cho phép nhập số bất kỳ (ví dụ `9999` hoặc `-5`). | Kiểm soát trong Constructor của `Task`. Ném ra ngoại lệ `std::invalid_argument` nếu độ ưu tiên nằm ngoài khoảng `[1, 10]`. |
| **Độ bền bỉ đầu vào (CLI)** | Nhập sai kiểu dữ liệu (ví dụ gõ chữ `abc` thay vì nhập số) sẽ khiến `std::cin` rơi vào trạng thái lỗi và gây **vòng lặp vô hạn** làm treo ứng dụng. | Xây dựng các hàm nhập an toàn (`getSafeInt`, `getSafeDate`) tự động xóa bộ đệm bàn phím và reset trạng thái lỗi khi nhập sai, yêu cầu nhập lại. |
| **Sửa lỗi Logic** | Lệnh gia hạn deadline (phím `5`) báo thành công `"Da gia han 1 ngay!"` ngay cả khi người dùng chọn chỉ mục không tồn tại. | Sửa hàm `extendTask` trả về `bool` biểu thị trạng thái thành công. Chỉ thông báo thành công khi gia hạn thành công. |
| **Mock dữ liệu (10k task)** | 10,000 task mẫu được tạo ra có ngày bắt đầu, hạn chót và độ ưu tiên giống hệt nhau (gắn cứng từ `1/1/2026` đến `31/12/2026`). | Tự động sinh ngẫu nhiên ngày bắt đầu trong năm 2026, tự động tính hạn chót hợp lệ (cộng thêm 1-90 ngày) và sinh ngẫu nhiên độ ưu tiên. |
| **Cấu hình VS Code** | Biên dịch file đơn lẻ đang mở (`active file`). | Cấu hình sẵn `.vscode/tasks.json` dạng `shell` (biên dịch `*.cpp` ra `main.exe`) và `.vscode/launch.json` để chạy debug dự án đa file dễ dàng bằng phím `F5`. |

---

## Hướng dẫn cài đặt và chạy thử nghiệm (Dành cho Team)

### Cách 1: Chạy trực tiếp trên VS Code
1. Mở thư mục dự án này bằng phần mềm VS Code.
2. Đảm bảo máy tính đã cài đặt trình biên dịch C++ (ví dụ: MinGW).
3. Nhấn phím **`F5`** (hoặc chọn menu **Run** -> **Start Debugging**). VS Code sẽ tự động biên dịch toàn bộ các file `.cpp` và khởi chạy chương trình trong Terminal tích hợp.

### Cách 2: Biên dịch thủ công từ dòng lệnh
Mở terminal (như Git Bash hoặc Command Prompt) tại thư mục dự án và chạy các lệnh:

*   **Trên Windows (Command Prompt / PowerShell):**
    ```bash
    g++ -static -static-libgcc -static-libstdc++ *.cpp -o main.exe
    .\main.exe
    ```
*   **Trên Git Bash / macOS / Linux:**
    ```bash
    g++ *.cpp -o main
    ./main
    ```
