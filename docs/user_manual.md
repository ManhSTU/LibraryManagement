# TÀI LIỆU HƯỚNG DẪN CÀI ĐẶT VÀ SỬ DỤNG CHƯƠNG TRÌNH (USER MANUAL)

**Đồ án Tin học – Học kỳ I (2026–2027)**  
**Đề tài:** Xây dựng Chương trình Quản lý Thư viện bằng Ngôn ngữ C++  
**Giảng viên hướng dẫn:** Thầy Lương An Vinh

\---

## LỜI MỞ ĐẦU

Kính gửi Thầy **Lương An Vinh**,

Tài liệu này được biên soạn nhằm hỗ trợ Thầy trong quá trình thiết lập môi trường biên dịch trên **Microsoft Visual Studio**, tích hợp bộ dữ liệu mẫu và trải nghiệm, kiểm thử đầy đủ các chức năng của **Chương trình Quản lý Thư viện**.

Hệ thống được xây dựng hoàn toàn bằng ngôn ngữ C++ (chuẩn C++11 trở lên), vận hành trên nền tảng tệp nhị phân (`.bin`) và tệp văn bản (`.txt`, `.csv`) mà không sử dụng hệ quản trị cơ sở dữ liệu, kết hợp các cấu trúc dữ liệu chuyên biệt (Cây AVL, Cây BST, Bảng băm, Danh sách liên kết đơn, Mảng động, Đồ thị và Cây Trie).

\---

## 1\. CẤU TRÚC MÃ NGUỒN \& BỘ DỮ LIỆU MẪU TRONG REPOSITORY

Trong gói nộp bài (Repository), các tệp liên quan được tổ chức thành các thư mục như sau:

```text
Library\\\_Management/
├── include/                      # Thư mục chứa các tệp tiêu đề (.h)
│   ├── DangNhap.h
│   ├── MuonTra.h
│   ├── QuanLyDocGia.h
│   ├── QuanLySach.h
│   └── ThongKeBaoCao.h
├── src/                          # Thư mục chứa các tệp mã nguồn (.cpp)
│   ├── main.cpp
│   ├── DangNhap.cpp
│   ├── MuonTra.cpp
│   ├── QuanLyDocGia.cpp
│   ├── QuanLySach.cpp
│   └── ThongKeBaoCao.cpp
└── data/                         # Thư mục chứa dữ liệu mẫu
    └── DataMacDinh/              # Bộ dữ liệu mẫu mặc định của hệ thống
        ├── accounts.txt          # Danh sách tài khoản Admin, Thủ thư, Độc giả
        ├── dmSachisbnASC.bin     # Danh mục sách sắp xếp tăng dần theo ISBN (AVL/BST)
        ├── dmSachisbnDESC.bin    # Danh mục sách sắp xếp giảm dần theo ISBN
        ├── DocGia.bin            # Dữ liệu độc giả (Hash Table)
        ├── PhieuMuon.bin         # Dữ liệu phiếu mượn (Singly Linked List)
        ├── LichSuGD.bin          # Lịch sử giao dịch mượn/trả (Dynamic Array)
        └── log\\\_giaodich.txt      # Nhật ký giao dịch dạng văn bản
```

\---

## 2\. HƯỚNG DẪN CÀI ĐẶT TRÊN VISUAL STUDIO \& TÍCH HỢP DỮ LIỆU MẪU

### Bước 1: Tạo Project mới trên Visual Studio

1. Mở **Microsoft Visual Studio**.
2. Chọn **Create a new project** $\\rightarrow$ chọn mẫu **Empty Project (C++)** $\\rightarrow$ nhấn **Next**.
3. Đặt tên Project (ví dụ: `QuanLyThuVien`) và nhấn **Create**.

### Bước 2: Thêm các tệp mã nguồn (`.h` và `.cpp`) vào Project

1. Sao chép toàn bộ các tệp trong thư mục `include/` và `src/` vào thư mục chứa mã nguồn của Project (`<Solution Name>\\\\<Project Name>\\\\`).
2. Trong cửa sổ **Solution Explorer** của Visual Studio:

   * Nhấn chuột phải vào **Header Files** $\\rightarrow$ **Add** $\\rightarrow$ **Existing Item...** $\\rightarrow$ chọn tất cả các tệp `.h` (`DangNhap.h`, `MuonTra.h`, `QuanLyDocGia.h`, `QuanLySach.h`, `ThongKeBaoCao.h`).
   * Nhấn chuột phải vào **Source Files** $\\rightarrow$ **Add** $\\rightarrow$ **Existing Item...** $\\rightarrow$ chọn tất cả các tệp `.cpp` (`main.cpp`, `DangNhap.cpp`, `MuonTra.cpp`, `QuanLyDocGia.cpp`, `QuanLySach.cpp`, `ThongKeBaoCao.cpp`).

### Bước 3: Tích hợp bộ dữ liệu mẫu (`DataMacDinh`)

Chương trình được thiết kế để tự động tạo và đọc dữ liệu từ thư mục `DataMacDinh` nằm cùng cấp với thư mục làm việc của Project. Để chạy demo ngay với bộ dữ liệu mẫu có sẵn:

1. Mở thư mục `data/` trong gói nộp bài.
2. **Copy (Sao chép)** toàn bộ thư mục **`DataMacDinh`** (bao gồm 7 tệp dữ liệu mẫu bên trong).
3. **Paste (Dán)** thư mục `DataMacDinh` trực tiếp vào đường dẫn thư mục Project trên Visual Studio theo cấu trúc:

```text
   <Solution Name>/<Project Name>/DataMacDinh/
   ```

*(Lưu ý: Nếu chạy trực tiếp từ tệp `.exe` biên dịch sẵn, Thầy vui lòng đặt thư mục `DataMacDinh` nằm cùng thư mục với tệp `.exe` đó).*

### Bước 4: Biên dịch và Chạy chương trình

1. Trên thanh công cụ của Visual Studio, chọn cấu hình **Debug** hoặc **Release** (nền tảng `x64` hoặc `x86`).
2. Nhấn tổ hợp phím **`Ctrl + F5`** (Start Without Debugging) hoặc nhấn nút **Local Windows Debugger**.
3. Khi khởi động, màn hình Console sẽ hiển thị thông báo đã nạp thành công danh sách tài khoản, đầu sách, độc giả, phiếu mượn và lịch sử giao dịch từ thư mục `DataMacDinh\\\\`.

\---

## 3\. THÔNG TIN ĐĂNG NHẬP \& PHÂN QUYỀN DEMO

Hệ thống hỗ trợ 3 vai trò người dùng với màu sắc giao diện Console và quyền hạn riêng biệt. Thầy có thể sử dụng các tài khoản mẫu đã có sẵn trong tệp `DataMacDinh\\\\accounts.txt` để kiểm thử:

|Vai trò|Tên đăng nhập (Username)|Mật khẩu (Password)|CMND/Mã liên kết|Phạm vi quyền hạn|
|-|-|-|-|-|
|**Admin**|`ManhNghia`|`doantinhoc2026`|`ADMIN`|Toàn quyền quản trị (Thêm/Xóa/Sửa dữ liệu, Xuất/Nhập file `.bin`, Đo hiệu năng, Tạo tài khoản Thủ thư).|
|**Thủ thư**|`NDManh`|`manhmeo`|`THUTHU1`|Quản lý nghiệp vụ thư viện (Thêm/Sửa sách \& độc giả, Lập phiếu mượn/trả, Thống kê \& Xuất báo cáo). Không có quyền xóa dữ liệu gốc.|
|**Thủ thư**|`LTNghia`|`Nghialazy`|`THUTHU2`|Tương tự quyền Thủ thư trên.|
|**Độc giả**|`docgia1` *(hoặc nhập CMND `001000000001`)*|`dg123`|`001000000001`|Tra cứu sách, nhận gợi ý sách, xem/cập nhật liên hệ cá nhân, xem phiếu mượn \& lịch sử của bản thân.|
|**Độc giả**|`docgia2` *(hoặc `001000000002`)*|`dg234`|`001000000002`|Tương tự quyền Độc giả (tương ứng độc giả *Trần Quốc Bảo*).|
|**Độc giả**|`docgia3` *(hoặc `001000000003`)*|`dg345`|`001000000003`|Tương tự quyền Độc giả (tương ứng độc giả *Lê Thị Thu Hà*).|
|**Độc giả**|`docgia4` *(hoặc `001000000004`)*|`dg456`|`001000000004`|Tương tự quyền Độc giả (tương ứng độc giả *Phạm Hoàng Nam*).|

> \\\*\\\*Cơ chế Sao lưu tự động (Backup):\\\*\\\* Ngay khi đăng nhập thành công bằng quyền \\\*\\\*Admin\\\*\\\* hoặc \\\*\\\*Thủ thư\\\*\\\*, hệ thống tự động tạo thư mục `Backup\\\\` và sao lưu toàn bộ tệp dữ liệu trong `DataMacDinh\\\\` theo định dạng `<TenFile>\\\_YYYY-MM-DD.<ext>` (tối đa 1 lần/ngày cho mỗi tệp).

\---

## 4\. HƯỚNG DẪN VẬN HÀNH CÁC CHỨC NĂNG CHI TIẾT

### 4.1. Màn hình Đăng nhập (`DangNhap.h` / `DangNhap.cpp`)

* **`Phím 1` – Đăng nhập hệ thống:** Chọn vai trò (`1`: Admin, `2`: Thủ thư, `3`: Độc giả), sau đó nhập Username (riêng Độc giả có thể dùng trực tiếp số CMND) và Password.
* **`Phím 2` – Đăng ký tài khoản Độc giả:** Tạo tài khoản mới cho độc giả và liên kết với số CMND/CCCD để tra cứu dữ liệu cá nhân.
* **`Phím 3` – Đăng ký tài khoản Thủ thư:** Yêu cầu nhập đúng mã xác nhận của Admin trước khi khởi tạo tài khoản Thủ thư mới.
* **`Phím 4` – Đổi mật khẩu:** Cập nhật mật khẩu mới và ghi trực tiếp vào tệp `DataMacDinh\\\\accounts.txt`.
* **`Phím 0` – Thoát chương trình:** Lưu toàn bộ dữ liệu và đóng ứng dụng an toàn.

### 4.2. Phân hệ Quản lý Sách (`QuanLySach.h` / `QuanLySach.cpp`)

Dữ liệu sách được lưu trữ trên **Cây cân bằng AVL** (khóa là `ISBN`) và tự động đồng bộ xuống 2 tệp `dmSachisbnASC.bin` và `dmSachisbnDESC.bin`.

* **Các chức năng chính (Menu Admin / Thủ thư):**

  1. **Thêm sách mới (`Phím 1`):** Nhập `ISBN` (chỉ gồm chữ số, tối đa 13 ký tự, không trùng lặp), `Tên sách`, `Tác giả`, `Thể loại`, `Năm xuất bản`, `Số lượng`.
  2. **Xóa sách theo ISBN (`Phím 2` – Chỉ Admin):** Xóa đầu sách khỏi cây AVL và tự động cân bằng lại cây.
  3. **Sửa thông tin sách (`Phím 3`):** Nhập mã `ISBN` cần sửa; tại các trường thông tin mới, nhấn **`Enter`** nếu muốn giữ nguyên thông tin cũ.
  4. **Tìm sách theo mã ISBN (`Phím 4`):** Tìm kiếm nhị phân trên cây AVL với độ phức tạp $O(\\log n)$.
  5. **In danh mục sách (`Phím 5`):** Chuyển dữ liệu sang **Cây BST** và duyệt trung thứ tự (In-order) để hiển thị danh mục theo mã `ISBN` tăng dần.
  6. **Tìm theo tiền tố tên sách (`Phím 6` – Autocomplete):** Nhập các ký tự đầu của tên sách (không phân biệt hoa/thường); hệ thống dựng **Cây Trie** để liệt kê nhanh tất cả đầu sách có tiền tố trùng khớp.
  7. **Gợi ý sách cùng thể loại (`Phím 7`):** Xây dựng **Đồ thị vô hướng (Danh sách kề)** kết nối các sách cùng thể loại. Nhập tên thể loại (viết không dấu, chính xác tên thể loại trong dữ liệu mẫu) và chọn thuật toán duyệt **`1` (BFS)** hoặc **`2` (DFS)**.
  8. **Xuất / Nhập danh mục sách ra tệp văn bản `.txt` (`Phím 8` \& `Phím 9`):** Thao tác với thư mục `FileChuyenBiet\\\\` (mặc định `DanhMucSach.txt`), định dạng mỗi dòng: `ISBN|TenSach|TacGia|TheLoai|NamXB|SoLuong`.
  9. **Xuất / Nhập tệp nhị phân thủ công (`Phím 10` \& `Phím 11` – Chỉ Admin):** Sao xuất hoặc khôi phục dữ liệu sách từ thư mục `FileChuyenBiet\\\\`.
* *(Với tài khoản **Độc giả**, menu chỉ hiển thị 4 chức năng tra cứu và nhận gợi ý sách).*

### 4.3. Phân hệ Quản lý Độc giả (`QuanLyDocGia.h` / `QuanLyDocGia.cpp`)

Hồ sơ độc giả được tổ chức bằng **Bảng băm (Hash Table)** với khóa băm là số `CMND` và xử lý va chạm bằng phương pháp nối kết trực tiếp (**Separate Chaining**).

* **Các chức năng chính (Menu Admin / Thủ thư):**

  1. **Thêm độc giả mới (`Phím 1`):** Nhập `CMND` (chỉ gồm số, tối đa 15 ký tự, duy nhất), `Họ tên`, `Email`, `SĐT` và `Loại thẻ` (`Sinh vien`, `Giang vien`, `VIP`).
  2. **Xóa độc giả theo CMND (`Phím 2` – Chỉ Admin):** Hệ thống kiểm tra ràng buộc và từ chối xóa nếu độc giả đang giữ sách chưa trả.
  3. **Sửa thông tin độc giả (`Phím 3`):** Nhập `CMND` cần sửa; nhấn **`Enter`** tại các trường không thay đổi.
  4. **Tìm độc giả theo CMND (`Phím 4`):** Truy xuất trực tiếp qua bảng băm với độ phức tạp trung bình $O(1)$.
  5. **In danh sách độc giả (`Phím 5`):** Hiển thị toàn bộ độc giả đang quản lý.
  6. **Thống kê độc giả theo loại thẻ (`Phím 6`):** Đếm số lượng độc giả theo từng nhóm thẻ.
  7. **So sánh hiệu năng tìm kiếm (`Phím 7` – Chỉ Admin):** Chạy thực nghiệm 100.000 lần truy vấn để so sánh thời gian (ms) giữa **Bảng băm** và **Tìm kiếm tuần tự**.
  8. **Xuất / Nhập tệp nhị phân (`Phím 8` \& `Phím 9` – Chỉ Admin):** Lưu/nạp dữ liệu độc giả tại thư mục `FileChuyenBiet\\\\`.
* *(Với tài khoản **Độc giả**, người dùng có thể xem thông tin thẻ gắn với CMND đăng nhập và tự cập nhật Email/SĐT cá nhân).*

### 4.4. Phân hệ Mượn – Trả sách (`MuonTra.h` / `MuonTra.cpp`)

Danh sách phiếu mượn được lưu trữ bằng **Danh sách liên kết đơn**, lịch sử giao dịch lưu trong **Mảng động** (tự động nhân đôi kích thước khi đầy) và ghi nhật ký văn bản vào `DataMacDinh\\\\log\\\_giaodich.txt`.

* **Các quy tắc nghiệp vụ được áp dụng:**

  * Định dạng ngày tháng nhập vào là số nguyên 8 chữ số **`YYYYMMDD`** (ví dụ: `20261215`).
  * **Kiểm tra ràng buộc khi mượn:** Từ chối lập phiếu nếu độc giả đang có sách quá hạn chưa trả, đã mượn đạt số lượng tối đa cho phép, hoặc đầu sách trong kho đã hết (`SoLuong <= 0`).
  * **Tính tiền phạt quá hạn:** Nếu ngày trả thực tế trễ hơn ngày hẹn trả, tiền phạt được tính theo công thức:
$$\\text{Tiền phạt} = (\\text{Ngày trả thực tế} - \\text{Ngày hẹn trả}) \\times \\text{Phí phạt mỗi ngày}$$
* **Các chức năng chính:**

  1. **Lập phiếu mượn sách (`Phím 1`):** Nhập `Mã phiếu` (ví dụ: `PM031`), `CMND` độc giả (ví dụ: `001000000001`), `ISBN` sách, `Ngày mượn` và `Ngày hẹn trả`. Số lượng sách trong kho tự động giảm đi `1`.
  2. **Trả sách \& Tính tiền phạt (`Phím 2`):** Nhập `Mã phiếu` đang mượn (ví dụ: `PM003`, `PM005`, `PM008` trong bộ dữ liệu mẫu) và `Ngày trả thực tế`. Hệ thống tự động tính số ngày trễ, tiền phạt và cộng trả `1` cuốn vào kho sách.
  3. **Xem danh sách phiếu mượn (`Phím 3`) \& Xem lịch sử giao dịch (`Phím 4`):** Hiển thị toàn bộ phiếu mượn và lịch sử `MUON`/`TRA`.
  4. **Thống kê tổng quan mượn – trả (`Phím 5`):** Hiển thị tổng số phiếu, số phiếu đang mượn, số phiếu đã trả và tổng tiền phạt thu được.
  5. **Xuất / Nhập tệp phiếu mượn (`Phím 6` \& `Phím 7` – Chỉ Admin):** Thao tác tệp `.bin` trong thư mục `FileChuyenBiet\\\\`.
* *(Với tài khoản **Độc giả**, menu cho phép xem danh sách phiếu mượn và lịch sử giao dịch của riêng mình).*

### 4.5. Phân hệ Thống kê – Báo cáo (`ThongKeBaoCao.h` / `ThongKeBaoCao.cpp`)

Tổng hợp dữ liệu trực tiếp từ lịch sử giao dịch, cây AVL sách và bảng băm độc giả:

1. **Thống kê lượt mượn theo tháng (`Phím 1`):** Nhóm lượt mượn theo `MM/YYYY` và tự động xuất ra `FileChuyenBiet\\\\TK\\\_LuotMuon\\\_Thang.txt`.
2. **Thống kê lượt mượn theo thể loại (`Phím 2`):** Xếp hạng lượt mượn theo thể loại và xuất ra `FileChuyenBiet\\\\TK\\\_LuotMuon\\\_TheLoai.txt`.
3. **Thống kê lượt mượn theo độc giả (`Phím 3` – Admin/Thủ thư):** Xuất ra `FileChuyenBiet\\\\TK\\\_LuotMuon\\\_DocGia.txt`.
4. **Top 10 sách được mượn nhiều nhất (`Phím 4`):** Xuất ra `FileChuyenBiet\\\\Top10\\\_SachMuon.txt`.
5. **Top 10 độc giả mượn nhiều nhất (`Phím 5` – Admin/Thủ thư):** Xuất ra `FileChuyenBiet\\\\Top10\\\_DocGiaMuon.txt`.
6. **Xuất báo cáo tổng hợp `.txt` (`Phím 6` – Admin/Thủ thư):** Xuất báo cáo đầy đủ 6 mục ra `FileChuyenBiet\\\\BaoCao\\\_ThuVien.txt`.
7. **Xuất báo cáo tổng hợp `.csv` (`Phím 7` – Admin/Thủ thư):** Xuất tệp định dạng UTF-8 có BOM (`FileChuyenBiet\\\\BaoCao\\\_ThuVien.csv`) để mở trực tiếp trên Microsoft Excel mà không bị lỗi hiển thị.

\---

## 5\. LƯU Ý KHI KẾT THÚC PHIÊN LÀM VIỆC

* Khi chọn **`Phím 0` (Lưu tất cả dữ liệu \& Thoát chương trình)** tại menu chính, hệ thống sẽ tự động ghi đè cập nhật toàn bộ dữ liệu mới nhất vào thư mục `DataMacDinh\\\\`, đồng thời cập nhật lại các tệp báo cáo trong `FileChuyenBiet\\\\` và giải phóng toàn bộ bộ nhớ động (Cây AVL, Bảng băm, Danh sách liên kết, Mảng động).
* Để khôi phục lại trạng thái dữ liệu mẫu ban đầu sau khi kiểm thử, Thầy chỉ cần sao chép lại thư mục `data\\\\DataMacDinh\\\\` gốc ghi đè vào thư mục làm việc của Project (hoặc lấy bản sao lưu trong thư mục `Backup\\\\`).

