# TÀI LIỆU HƯỚNG DẪN CÀI ĐẶT VÀ SỬ DỤNG CHƯƠNG TRÌNH (USER MANUAL)

**Đồ án Tin học – Học kỳ I (2026–2027)**  
**Đề tài:** Xây dựng Chương trình Quản lý Thư viện bằng Ngôn ngữ C++  
**Giảng viên hướng dẫn:** Thầy Lương An Vinh  
**Nhóm thực hiện:** Lê Trọng Nghĩa – Nguyễn Đình Mạnh  

---

## LỜI MỞ ĐẦU

Kính gửi Thầy **Lương An Vinh**,

Tài liệu này hướng dẫn cách mở dự án, biên dịch và trải nghiệm đầy đủ các chức năng của **Chương trình Quản lý Thư viện**. Hệ thống được xây dựng hoàn toàn bằng ngôn ngữ C++ (chuẩn C++14), lưu trữ dữ liệu bằng tệp nhị phân (`.bin`) và tệp văn bản (`.txt`, `.csv`) mà **không sử dụng cơ sở dữ liệu**, kết hợp 7 cấu trúc dữ liệu chuyên biệt (**Cây AVL, Cây BST, Bảng băm, Danh sách liên kết đơn, Mảng động, Đồ thị danh sách kề và Cây Trie**).

---

## 1. CẤU TRÚC THƯ MỤC DỰ ÁN

```text
LibraryManagement/
├── Makefile                      # Tệp tự động hóa biên dịch, nạp dữ liệu & dọn dẹp (nmake)
├── README.md                     # Tài liệu hướng dẫn cài đặt và sử dụng chương trình
├── include/                      # Thư mục chứa các tệp tiêu đề (.h)
│   ├── DangNhap.h                # Quản lý phân quyền, tài khoản, mã xác nhận Admin & sao lưu
│   ├── QuanLySach.h              # Quản lý sách (Cây AVL, BST, Trie, Đồ thị gợi ý)
│   ├── QuanLyDocGia.h            # Quản lý độc giả (Bảng băm Separate Chaining)
│   ├── MuonTra.h                 # Quản lý mượn - trả (Danh sách liên kết đơn & Mảng động)
│   └── ThongKeBaoCao.h           # Thống kê, xếp hạng Top 10 & xuất báo cáo (.txt / .csv)
├── src/                          # Thư mục chứa các tệp mã nguồn (.cpp)
│   ├── main.cpp                  # Luồng điều khiển chính, menu phân quyền & tự động lưu
│   ├── DangNhap.cpp
│   ├── QuanLySach.cpp
│   ├── QuanLyDocGia.cpp
│   ├── MuonTra.cpp
│   └── ThongKeBaoCao.cpp
├── data/
│   └── DataMacDinh/              # Bộ dữ liệu mẫu gốc (50 sách, 20 độc giả, 30 phiếu mượn)
│       ├── accounts.txt          # Danh sách 23 tài khoản (1 Admin, 2 Thủ thư, 20 Độc giả)
│       ├── MaThuThu.txt          # Danh sách mã xác nhận Admin cấp cho Thủ thư đăng ký
│       ├── dmSachisbnASC.bin     # Danh mục sách sắp xếp tăng dần theo ISBN
│       ├── dmSachisbnDESC.bin    # Danh mục sách sắp xếp giảm dần theo ISBN
│       ├── DocGia.bin            # Dữ liệu 20 độc giả
│       ├── PhieuMuon.bin         # Dữ liệu 30 phiếu mượn
│       ├── LichSuGD.bin          # Lịch sử 46 giao dịch mượn/trả
│       └── log_giaodich.txt      # Nhật ký giao dịch dạng văn bản
└── docs/                         # Tài liệu đặc tả (SRS), phân quyền hệ thống & báo cáo
```

---

## 2. HƯỚNG DẪN MỞ DỰ ÁN VÀ CHẠY CHƯƠNG TRÌNH

Thầy thực hiện đúng theo các bước sau để biên dịch và khởi chạy chương trình:

1. **Mở tệp `Makefile`:**
   * Vào thư mục gốc `LibraryManagement/`, nhấn chuột phải vào tệp **`Makefile`** $\rightarrow$ chọn **Open with** $\rightarrow$ chọn **Microsoft Visual Studio Version Selector** (hoặc nhấp đúp trực tiếp nếu đã liên kết mặc định).
2. **Mở cửa sổ dòng lệnh (Terminal) trong Visual Studio:**
   * Trên thanh menu phía trên của Visual Studio, chọn **View** $\rightarrow$ chọn **Terminal** (cửa sổ **Developer PowerShell** sẽ mở ra ở nửa dưới màn hình và tự động trỏ sẵn vào thư mục dự án).
3. **Biên dịch và khởi chạy chương trình:**
   * Gõ lệnh sau vào cửa sổ Terminal và nhấn **Enter**:
     ```powershell
     nmake run
     ```
   * *Hệ thống sẽ tự động sao chép bộ dữ liệu mẫu từ `data\DataMacDinh\` sang thư mục làm việc `DataMacDinh\`, biên dịch toàn bộ mã nguồn C++ và mở giao diện chương trình.*
4. **Dọn dẹp tệp tạm sau khi kiểm thử xong (tùy chọn):**
   * Sau khi thoát chương trình (`Phím 0`), nếu muốn xóa các tệp biên dịch tạm (`obj/`, `LibraryManagement.exe`, `build_x86.bat`) và đưa dữ liệu về trạng thái ban đầu, gõ lệnh:
     ```powershell
     nmake clean
     ```

---

## 3. TÀI KHOẢN ĐĂNG NHẬP & PHÂN QUYỀN HỆ THỐNG

### 3.1. Tài khoản mẫu đại diện cho từng quyền
Thầy có thể dùng trực tiếp 3 tài khoản đại diện dưới đây để kiểm thử nhanh, hoặc mở tệp **`data\DataMacDinh\accounts.txt`** để xem và chọn bất kỳ tài khoản nào trong danh sách **23 tài khoản** có sẵn (1 Admin, 2 Thủ thư, 20 Độc giả):

| Vai trò | Tên đăng nhập (Username) | Mật khẩu (Password) | Định danh / CMND | Màu giao diện |
| :--- | :--- | :--- | :--- | :--- |
| **Admin** | `ManhNghia` | `doantinhoc2026` | `ADMIN` | Đỏ sáng |
| **Thủ thư** | `NDManh` | `manhmeo` | `THUTHU1` | Xanh ngọc sáng |
| **Độc giả** | `docgia1` *(hoặc CMND `001000000001`)* | `dg123` | `001000000001` | Xanh lá sáng |

*(Ghi chú: Để thử chức năng đăng ký tài khoản Thủ thư mới tại màn hình đăng nhập, Thầy có thể dùng mã xác nhận chưa sử dụng có sẵn trong `MaThuThu.txt` là **`TTba`**).*

### 3.2. Chi tiết chức năng của từng quyền hạn

#### 1. Quyền ADMIN (Quản trị viên hệ thống – Toàn quyền)
* **Quản lý Sách:**
  * Thêm sách mới, sửa thông tin sách theo mã ISBN.
  * **Xóa sách theo mã ISBN** *(độc quyền Admin)*.
  * Tìm sách theo mã ISBN (Cây AVL), tìm theo tiền tố tên sách (Cây Trie – Autocomplete), gợi ý sách cùng thể loại (Đồ thị BFS/DFS).
  * In danh mục sách sắp xếp tăng dần theo ISBN (Cây BST – duyệt In-order).
  * Xuất / Nhập danh mục sách ra tệp văn bản (`.txt`) trong thư mục `FileChuyenBiet\`.
  * **Xuất / Nhập tệp nhị phân (`.bin`) thủ công** *(độc quyền Admin)*.
* **Quản lý Độc giả:**
  * Thêm độc giả mới, sửa thông tin độc giả theo CMND.
  * **Xóa độc giả theo CMND** *(độc quyền Admin, có kiểm tra ràng buộc nếu độc giả đang mượn sách)*.
  * Tìm kiếm độc giả theo CMND (Bảng băm), in danh sách độc giả, thống kê số lượng theo loại thẻ (`Sinh vien`, `Giang vien`, `VIP`).
  * **Đo và so sánh hiệu năng tìm kiếm** giữa Bảng băm và Tìm kiếm tuần tự *(độc quyền Admin)*.
  * **Xuất / Nhập tệp nhị phân độc giả thủ công** *(độc quyền Admin)*.
* **Quản lý Mượn – Trả sách:**
  * Lập phiếu mượn sách (tự động kiểm tra sách quá hạn, giới hạn tối đa 5 cuốn và số lượng tồn kho).
  * Xử lý trả sách & tự động tính tiền phạt quá hạn (`5.000 VNĐ/ngày`).
  * Xem toàn bộ danh sách phiếu mượn, xem lịch sử giao dịch (`MUON`/`TRA`) và thống kê tổng quan.
  * **Xuất / Nhập tệp nhị phân phiếu mượn thủ công** *(độc quyền Admin)*.
* **Thống kê – Báo cáo:**
  * Xem và xuất tệp thống kê lượt mượn theo Tháng, theo Thể loại, theo Độc giả.
  * Xem và xuất tệp Top 10 sách được mượn nhiều nhất và Top 10 độc giả mượn nhiều nhất.
  * Xuất báo cáo tổng hợp toàn thư viện ra tệp văn bản (`.txt`) và tệp bảng tính Excel chuẩn UTF-8 (`.csv`).
* **Quản lý Tài khoản & Mã xác nhận:**
  * **Tạo và xem danh sách mã xác nhận cấp cho Thủ thư đăng ký** lưu tại `DataMacDinh\MaThuThu.txt` *(độc quyền Admin)*.
  * Đăng ký tài khoản Thủ thư mới, đổi mật khẩu tài khoản, đăng xuất.

#### 2. Quyền THỦ THƯ (Nhân viên nghiệp vụ thư viện)
* **Quản lý Sách:**
  * Thêm sách mới, sửa thông tin sách theo ISBN.
  * Tra cứu sách theo ISBN, tìm theo tiền tố tên sách, gợi ý sách cùng thể loại, in danh mục sách.
  * Xuất / Nhập danh mục sách ra tệp văn bản (`.txt`).
  * *Không được xóa sách khỏi hệ thống và không can thiệp tệp nhị phân gốc.*
* **Quản lý Độc giả:**
  * Đăng ký cấp thẻ độc giả mới, sửa thông tin độc giả theo CMND.
  * Tìm độc giả theo CMND, in danh sách độc giả, thống kê theo loại thẻ.
  * *Không được xóa hồ sơ độc giả.*
* **Quản lý Mượn – Trả sách:**
  * Lập phiếu mượn sách cho độc giả, nhận trả sách & tính tiền phạt quá hạn.
  * Xem danh sách phiếu mượn, xem lịch sử giao dịch và thống kê mượn – trả.
* **Thống kê – Báo cáo:**
  * Xem đầy đủ các thống kê và xuất báo cáo tổng hợp (`.txt`, `.csv`).
* **Tài khoản:**
  * Đổi mật khẩu cá nhân, đăng xuất.

#### 3. Quyền ĐỘC GIẢ (Người sử dụng thư viện)
* **Tra cứu Sách:**
  * Tìm sách theo mã ISBN, tìm sách theo tiền tố tên sách (Autocomplete).
  * Xem danh mục sách hiện có của thư viện và nhận gợi ý sách cùng thể loại.
* **Hồ sơ Độc giả cá nhân:**
  * Xem thông tin thẻ độc giả gắn với CMND của bản thân.
  * Tự cập nhật địa chỉ Email và Số điện thoại cá nhân.
* **Mượn – Trả cá nhân:**
  * Chỉ xem được danh sách phiếu mượn và lịch sử giao dịch của chính mình *(không xem được dữ liệu của độc giả khác)*.
* **Thống kê công khai:**
  * Xem lượt mượn theo tháng, lượt mượn theo thể loại và Top 10 sách nổi bật *(không xem được bảng xếp hạng cá nhân của độc giả khác)*.
* **Tài khoản:**
  * Tự đăng ký tài khoản độc giả mới, đổi mật khẩu, đăng xuất.

---

## 4. HƯỚNG DẪN SỬ DỤNG MENU CHƯƠNG TRÌNH

### 4.1. Menu Màn hình Đăng nhập (Khi khởi động)
* **`1` – Đăng nhập hệ thống:** Chọn vai trò (`1`: Admin, `2`: Thủ thư, `3`: Độc giả), nhập Username (hoặc CMND đối với Độc giả) và Password.
* **`2` – Đăng ký tài khoản Độc giả:** Tạo tài khoản mới liên kết với số CMND/CCCD.
* **`3` – Đăng ký tài khoản Thủ thư:** Nhập mã xác nhận còn hiệu lực (`true`) do Admin cấp (ví dụ: `TTba`) để tạo tài khoản Thủ thư mới.
* **`4` – Đổi mật khẩu:** Xác thực tài khoản và mật khẩu cũ để cập nhật mật khẩu mới.
* **`0` – Thoát chương trình:** Tự động lưu toàn bộ dữ liệu và thoát an toàn.

### 4.2. Menu Chính sau khi Đăng nhập
* **Đối với Admin:**
  * `1`: Quản lý sách (Toàn quyền)
  * `2`: Quản lý độc giả (Toàn quyền)
  * `3`: Quản lý mượn – trả sách (Toàn quyền)
  * `4`: Thống kê – Báo cáo
  * `5`: Tạo mã xác nhận đăng ký Thủ thư
  * `6`: Đăng ký tài khoản Thủ thư mới
  * `7`: Đổi mật khẩu tài khoản
  * `8`: Đăng xuất về màn hình đăng nhập
  * `0`: Lưu tất cả dữ liệu & Thoát chương trình
* **Đối với Thủ thư:**
  * `1`: Quản lý sách (Thêm / Sửa / Tra cứu / TXT)
  * `2`: Quản lý độc giả (Cấp thẻ / Sửa / Tra cứu)
  * `3`: Nghiệp vụ mượn – trả sách
  * `4`: Thống kê – Báo cáo
  * `5`: Đổi mật khẩu tài khoản
  * `6`: Đăng xuất về màn hình đăng nhập
  * `0`: Lưu tất cả dữ liệu & Thoát chương trình
* **Đối với Độc giả:**
  * `1`: Tra cứu sách & Gợi ý sách cùng thể loại
  * `2`: Hồ sơ độc giả cá nhân
  * `3`: Xem phiếu mượn & Lịch sử giao dịch của tôi
  * `4`: Xem thống kê sách nổi bật
  * `5`: Đổi mật khẩu tài khoản
  * `6`: Đăng xuất về màn hình đăng nhập
  * `0`: Lưu dữ liệu & Thoát chương trình

### 4.3. Quy tắc nhập liệu & Cơ chế lưu trữ tự động
* **Định dạng ngày tháng:** Nhập số nguyên 8 chữ số **`YYYYMMDD`** (ví dụ: `20261222`).
* **Sửa thông tin:** Khi sửa sách hoặc độc giả, nhấn phím **`Enter`** tại các trường không thay đổi để giữ nguyên dữ liệu cũ.
* **Sao lưu tự động (`Backup\`):** Mỗi khi đăng nhập bằng bất kỳ quyền nào hoặc khi đổi mật khẩu, tệp `accounts.txt` tự động được sao lưu theo ngày (`Backup\accounts_YYYY-MM-DD.txt`); khi đăng nhập quyền Admin hoặc Thủ thư, toàn bộ 8 tệp dữ liệu trong `DataMacDinh\` đều được sao lưu tự động 1 lần/ngày.
* **Lưu trữ khi thoát (`Phím 0`):** Toàn bộ dữ liệu thay đổi và các tệp báo cáo trong `FileChuyenBiet\` đều được tự động lưu xuống ổ cứng trước khi chương trình kết thúc.