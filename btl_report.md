# BÁO CÁO CHI TIẾT ĐỒ ÁN MÔN HỌC C++
**Môn học:** INT1339 - Ngôn ngữ lập trình C++  
**Đề tài:** Hệ thống quản lý công việc và thời gian thông minh - **CHRONOS**

---

### Ngày nộp: [Điền ngày nộp bài của bạn, ví dụ: 04/07/2026]
### Mã số Đồ Án Category: #2: Hệ thống quản lý thông tin và thời gian

---

## 1. Thông tin Chung (Project Identity)
*   **Tên Nhóm:** [Điền tên nhóm của bạn]
*   **Thành viên thực hiện:**
    1.  **[Họ tên thành viên 1 / ví dụ: Nguyễn Thanh Nhã]**: Thiết kế kiến trúc mã nguồn (tách các lớp thành các module `.h` và `.cpp` riêng biệt), cài đặt cấu trúc dữ liệu cho lớp `Date` (quản lý thời gian, năm nhuận, tăng ngày) và lớp `Task` (quản lý công việc, độ ưu tiên, tính toán độ khẩn cấp). Cấu hình tự động hóa biên dịch `.vscode` cho dự án đa file.
    2.  **[Họ tên thành viên 2]**: Thiết kế lớp `Project` quản lý nghiệp vụ và chức năng hoàn tác (Undo) bằng cấu trúc dữ liệu `std::stack`. Xây dựng giao diện menu tương tác CLI, tối ưu hiển thị dạng bảng (Table), lập trình các tính năng phân trang danh sách (Pagination), lọc danh sách Top 10 deadline khẩn cấp nhất, và vá các lỗi logic về dữ liệu đầu vào.
*   **Tiêu đề Đồ án:** Hệ thống quản lý công việc thông minh chống nghịch lý thời gian - **CHRONOS**

---

## 2. Mục tiêu & Phát biểu vấn đề (Objective & Problem Statement)
*   **Lý do:** Trong việc quản lý công việc hàng ngày, số lượng nhiệm vụ lớn thường gây trôi màn hình, khó theo dõi sát sao. Đặc biệt, các lỗi nhập liệu như đặt hạn chót trước ngày bắt đầu, nhập ngày không tồn tại (ngày 31/02), hoặc gõ nhầm chữ cái vào các ô nhập số gây treo chương trình (vòng lặp vô hạn) là những lỗi kinh điển khiến hệ thống mất ổn định. Đồ án này xây dựng một hệ thống quản lý có cấu trúc module rõ ràng, hiển thị trực quan dạng bảng phân trang và xử lý an toàn tuyệt đối mọi dữ liệu nhập vào từ người dùng.
*   **Logic cốt lõi:**
    *   **Lập trình hướng đối tượng (OOP):** Chia hệ thống thành 3 thực thể tương tác: lớp `Date` (ngày tháng), lớp `Task` (công việc có ngày bắt đầu, deadline, độ ưu tiên), lớp `Project` (dự án quản lý tập hợp các task).
    *   **Nạp chồng toán tử (Operator Overloading):** Nạp chồng toán tử so sánh `<, >, ==` trên lớp `Date` để so sánh các mốc thời gian; nạp chồng toán tử `<` trên lớp `Task` để sắp xếp công việc theo độ ưu tiên giảm dần và deadline gần nhất; nạp chồng toán tử tiền tố `++` trên lớp `Task` để gia hạn công việc nhanh thêm 1 ngày.
    *   **Hoàn tác (Undo) bằng cấu trúc dữ liệu Stack (LIFO):** Trước mỗi hành động thay đổi danh sách (Thêm, Xóa, Sắp xếp, Gia hạn), trạng thái hiện tại của dự án (`std::vector<Task>`) sẽ được đẩy (`push`) vào bộ nhớ lịch sử `std::stack<std::vector<Task>>`. Khi người dùng Undo, trạng thái cũ nhất sẽ được khôi phục (`pop`).
    *   **Vẽ bảng và phân trang:** Sử dụng thư viện `<iomanip>` để căn lề cột cố định. Chia danh sách thành các trang nhỏ (5 task/trang) và lưu chỉ số ID gốc để người dùng tương tác thuận tiện.
    *   **Xử lý an toàn bàn phím:** Viết các hàm nhập an toàn `getSafeInt`, `getSafeDate` sử dụng cơ chế xóa bộ đệm (`cin.ignore`) và reset trạng thái lỗi (`cin.clear`) khi nhập sai kiểu dữ liệu để ngăn ngừa treo máy/lặp vô hạn.

---

## 3. Thông số kỹ thuật tập dữ liệu (Data Specification)
*   **Nguồn:** Dữ liệu nhập thủ công từ bàn phím bởi người dùng khi vận hành (Data Entry) và dữ liệu mẫu ngẫu nhiên (Mock Data) lên tới 10,000 bản ghi do hệ thống tự sinh để kiểm tra hiệu năng.
*   **Kích thước:** Bộ nhớ RAM động lưu trữ từ 1 đến hơn 10,000 công việc.
*   **Lược đồ/Cấu trúc Dữ liệu:**
    *   `Date`: `day` (int), `month` (int), `year` (int)
    *   `Task`: `name` (string), `startDate` (Date), `deadline` (Date), `priority` (int), `completed` (bool)
    *   `Project`: `tasks` (std::vector<Task>), `history` (std::stack<std::vector<Task>>)
*   **Cách xử lý dữ liệu:**
    1.  **Nhập liệu:** Thông tin công việc được người dùng nhập vào. Trình nhập sẽ kiểm tra ngày tháng thực tế, độ ưu tiên (từ 1-10) và logic nghịch lý thời gian (deadline không được trước ngày bắt đầu).
    2.  **Xử lý lưu trữ:** Các công việc hợp lệ được thêm vào `std::vector` của lớp `Project`. Trạng thái trước khi thay đổi được ghi nhận lại trong `std::stack` lịch sử.
    3.  **Xử lý tính toán:** Hệ thống tính toán điểm khẩn cấp (`urgencyScore = priority * 10`) và sắp xếp thứ tự ưu tiên của các công việc.
    4.  **Kết xuất kết quả:** Hiển thị ra màn hình dạng bảng căn lề cố định, hỗ trợ lọc 10 công việc có deadline sớm nhất, hiển thị phân trang điều hướng bằng bàn phím.

---

## 4. Kiến trúc Hệ thống (System Architecture)
*   **Chương trình chính:** Tệp `main.cpp` quản lý vòng lặp CLI tương tác chính (`do-while` kết hợp `switch-case`), hiển thị menu lựa chọn và thực hiện điều hướng luồng nghiệp vụ.
*   **Các chương trình hỗ trợ:**
    *   Mô-đun `Date` (Date.h / Date.cpp): Quản lý và tính toán thời gian dương lịch.
    *   Mô-đun `Task` (Task.h / Task.cpp): Định nghĩa thông tin và logic nghiệp vụ của một công việc cụ thể.
    *   Mô-đun `Project` (Project.h / Project.cpp): Chứa logic nghiệp vụ quản lý dự án, vẽ bảng dữ liệu, phân trang và Undo.
*   **Lưu trữ:** Lưu trữ dữ liệu trong bộ nhớ trong (RAM) bằng các cấu trúc dữ liệu động của C++ Standard Template Library (STL) như `std::vector` (lưu danh sách động) và `std::stack` (lưu lịch sử). Định dạng hiển thị trực quan thông qua console.

---

## 5. Công nghệ sử dụng & Kế hoạch triển khai (Tech Stack & Implementation Plan)
*   **Ngôn ngữ lập trình:** C++ (Sử dụng tiêu chuẩn C++11 trở lên).
*   **Triển khai (Deployment):**
    *   Hệ điều hành tương thích: Windows, macOS, Linux.
    *   Trình biên dịch: GCC/G++ (khuyên dùng phiên bản MinGW trên Windows).
    *   Cấu hình tự động: Được thiết lập sẵn trong `.vscode/tasks.json` và `.vscode/launch.json` để tự động hóa biên dịch và debug dự án đa file dễ dàng bằng phím `F5` trong VS Code.
    *   Biên dịch thủ công trên terminal:
        *   Windows CMD/PowerShell: `g++ -static -static-libgcc -static-libstdc++ *.cpp -o main.exe`
        *   Git Bash / macOS / Linux: `g++ *.cpp -o main`
*   **Thư viện (Libraries/Frameworks):** Sử dụng các thư viện tiêu chuẩn C++ (STL): `<iostream>`, `<vector>`, `<stack>`, `<string>`, `<algorithm>`, `<stdexcept>` (bắt ngoại lệ), `<iomanip>` (định dạng bảng cột), `<limits>` (quản lý bộ đệm bàn phím), `<cstdlib>`, `<ctime>`.

---

## 6. Các chỉ số đánh giá và phân tích kết quả (Success Metrics & Analysis)
*   **Chỉ số định lượng (Quantitative Metric):**
    *   **Tính đúng đắn (Correctness):** 100% các chức năng thêm, xóa, sắp xếp, gia hạn và hoàn tác hoạt động đúng logic đã thiết kế.
    *   **Tính chính xác thời gian:** Chặn đứng hoàn toàn việc khởi tạo các ngày không có thực (như `31/02`, `31/04`, hoặc ngày âm) và các công việc có deadline nghịch lý.
    *   **Tính ổn định (Robustness):** Chương trình không bị crash hay rơi vào vòng lặp vô hạn khi người dùng cố tình nhập sai định dạng hoặc nhập dư khoảng trắng.
    *   **Hiệu năng xử lý (Performance):** Quản lý, sắp xếp và phân trang mượt mà đối với tập dữ liệu giả lập lên tới 10,000 bản ghi.
*   **Kịch bản xử lý lỗi (Failure Scenario) & Cách giải quyết:**
    *   *Kịch bản lỗi 1 (Nhập ngày phi thực tế):* Người dùng cố tình nhập ngày bắt đầu là ngày `31/04/2026` (tháng 4 chỉ có 30 ngày) $\rightarrow$ Trình kiểm tra `isValidDate()` phát hiện sai lệch, báo lỗi ngay lập tức và yêu cầu nhập lại, không cho phép tạo ngày hỏng.
    *   *Kịch bản lỗi 2 (Nhập sai kiểu dữ liệu gây treo ứng dụng):* Tại menu chọn, người dùng gõ vào chuỗi chữ cái `abc` $\rightarrow$ Trình `getSafeInt` bắt được trạng thái lỗi của `std::cin`, tiến hành gọi `cin.clear()` và `cin.ignore()` để xóa sạch ký tự thừa trong bộ đệm, in ra cảnh báo yêu cầu nhập lại số nguyên, giúp chương trình không bị treo hay lặp vô hạn.
    *   *Kịch bản lỗi 3 (Gia hạn công việc không tồn tại):* Danh sách dự án đang rỗng, người dùng chọn gia hạn deadline $\rightarrow$ Chương trình lập tức chặn lại và thông báo `"Danh sach rong! Khong co task de gia han."` thay vì yêu cầu nhập chỉ mục như phiên bản cũ.

---

## 7. Tiến độ Dự án (Project Milestones)
*   **Mốc 1 (Tuần 1):** Phân tích yêu cầu đề tài, xây dựng cấu trúc hướng đối tượng cho dự án. Thiết kế các lớp `Date`, `Task` và xây dựng cấu hình môi trường lập trình trong VS Code.
*   **Mốc 2 (Tuần 2):** Triển khai phân tách mã nguồn từ tệp gộp `baitaplon.cpp` sang các tệp module riêng biệt nhằm phục vụ làm việc nhóm. Thiết lập các toán tử nạp chồng `<, >, ==, ++` và triển khai cơ chế hoàn tác Undo sử dụng cấu trúc dữ liệu Stack.
*   **Mốc 3 (Tuần 3):** Tối ưu hóa hiển thị dữ liệu dạng bảng căn chỉnh cột (`setw`), lập trình tính năng phân trang điều hướng nâng cao và bộ lọc Top 10 deadline. Vá các lỗ hổng logic về dữ liệu đầu vào. Chạy thử nghiệm hiệu năng giả lập 10,000 task. Nghiệm thu và hoàn tất báo cáo đồ án.
