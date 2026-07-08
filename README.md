# CHRONOS - C++ Task Management System

Dự án Quản lý Công việc viết bằng C++ (BTL C++) hỗ trợ quản lý dự án, công việc, mức độ ưu tiên, hạn chót, hoàn tác (Undo) và hiển thị tối ưu.

---

## Hướng dẫn cài đặt và thiết lập môi trường chi tiết

Để chạy và phát triển dự án này, bạn cần thiết lập môi trường biên dịch C++ theo các bước dưới đây:

### Bước 1: Cài đặt Trình biên dịch C++ (g++) và GDB

#### 1. Trên hệ điều hành Windows (Khuyên dùng MSYS2)
1. Tải bộ cài đặt **MSYS2** từ trang chủ [msys2.org](https://www.msys2.org/).
2. Chạy file cài đặt và làm theo hướng dẫn mặc định.
3. Khi giao diện dòng lệnh MSYS2 mở ra, chạy lệnh sau để cài đặt công cụ phát triển GCC/G++ và GDB:
   ```bash
   pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain
   ```
4. **Thêm đường dẫn vào Biến môi trường (Environment Path):**
   * Tìm kiếm "Edit the system environment variables" (Chỉnh sửa biến môi trường hệ thống) từ Windows Search.
   * Chọn nút **Environment Variables...**
   * Trong phần **System variables**, nhấp đúp vào dòng **Path**.
   * Chọn **New** và thêm đường dẫn đến thư mục `bin` của MSYS2 (mặc định là `C:\msys64\mingw64\bin` hoặc `C:\msys64\ucrt64\bin`).
   * Nhấn **OK** để lưu lại và khởi động lại toàn bộ cửa sổ terminal hoặc VS Code đang mở.

#### 2. Trên hệ điều hành macOS
* Mở Terminal và cài đặt Xcode Command Line Tools bằng lệnh:
  ```bash
  xcode-select --install
  ```

#### 3. Trên hệ điều hành Linux (Ubuntu/Debian)
* Chạy lệnh sau trong Terminal:
  ```bash
  sudo apt update
  sudo apt install build-essential gdb
  ```

#### Kiểm tra cài đặt thành công:
Mở Terminal/Command Prompt mới và nhập các lệnh sau:
```bash
g++ --version
gdb --version
```
Nếu màn hình hiển thị thông tin phiên bản g++ (hỗ trợ C++17 trở lên) và gdb thì môi trường đã được cài đặt đúng.

---

### Bước 2: Cài đặt và Cấu hình trên VS Code (Visual Studio Code)

1. Tải và cài đặt [VS Code](https://code.visualstudio.com/).
2. Mở thư mục dự án bằng VS Code: **File** -> **Open Folder...** -> Chọn thư mục `BTL_C-`.
3. Cài đặt tiện ích mở rộng **C/C++** (được phát triển bởi Microsoft):
   * Nhấn tổ hợp phím `Ctrl + Shift + X` (hoặc biểu tượng Extensions bên thanh trái).
   * Tìm kiếm từ khóa `C/C++`.
   * Nhấn **Install** tiện ích mở rộng của Microsoft.

---

## Hướng dẫn biên dịch và chạy chương trình

### Cách 1: Chạy và Debug tự động bằng cấu hình sẵn của VS Code (Khuyên dùng)

Dự án đã được cấu hình sẵn các tác vụ build và debug trong thư mục `.vscode/` (bao gồm [tasks.json](file:///.vscode/tasks.json) và [launch.json](file:///.vscode/launch.json)).

1. **Biên dịch dự án (Build):**
   * Nhấn tổ hợp phím **`Ctrl + Shift + B`** để chạy tác vụ biên dịch tự động.
   * VS Code sẽ tự động biên dịch toàn bộ các file `.cpp` (`main.cpp`, `Date.cpp`, `Task.cpp`, `Project.cpp`) bằng trình biên dịch `g++` với tùy chọn `-std=c++17` để tạo ra file thực thi `main.exe` tại thư mục gốc.

2. **Chạy & Gỡ lỗi (Run & Debug):**
   * Nhấn phím **`F5`** (hoặc chọn menu **Run** -> **Start Debugging**).
   * Hệ thống sẽ tự động build lại nếu có thay đổi và mở một cửa sổ console ngoài (nhờ tùy chọn `"externalConsole": true` trong file cấu hình) để bạn thực hiện tương tác với giao diện chương trình CLI.
   * Bạn có thể đặt điểm dừng (Breakpoint) để debug từng dòng lệnh một cách trực quan.

### Cách 2: Biên dịch và chạy thủ công qua Dòng lệnh (Terminal)

Nếu không sử dụng tính năng tự động của VS Code, bạn có thể tự mở cửa sổ Terminal (PowerShell, Command Prompt hoặc Git Bash) tại thư mục gốc của dự án và làm như sau:

*   **Dành cho Windows (PowerShell / Command Prompt / Git Bash):**
    ```cmd
    # Biên dịch và liên kết tĩnh để tránh xung đột DLL hệ thống
    g++ -static -static-libgcc -static-libstdc++ *.cpp -o main.exe

    # Chạy chương trình
    .\main.exe
    ```

*   **Dành cho macOS / Linux:**
    ```bash
    # Biên dịch toàn bộ các file nguồn .cpp
    g++ -std=c++17 *.cpp -o main

    # Chạy chương trình
    ./main
    ```
