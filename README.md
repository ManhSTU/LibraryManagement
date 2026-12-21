# TÀI LIỆU HƯỚNG DẪN CÀI ĐẶT VÀ SỬ DỤNG CHƯƠNG TRÌNH (USER MANUAL)

**Đồ án Tin học – Học kỳ I (2026–2027)**  
**Đề tài:** Xây dựng Chương trình Quản lý Thư viện bằng Ngôn ngữ C++  
**Giảng viên hướng dẫn:** Thầy Lương An Vinh  
**Nhóm thực hiện:** Lê Trọng Nghĩa – Nguyễn Đình Mạnh  

---

## LỜI MỞ ĐẦU

Kính gửi Thầy **Lương An Vinh**,

Tài liệu này được biên soạn nhằm hỗ trợ Thầy trong quá trình thiết lập môi trường biên dịch (qua `nmake` / `Makefile` hoặc **Microsoft Visual Studio**), tích hợp bộ dữ liệu mẫu và trải nghiệm, kiểm thử đầy đủ các chức năng của **Chương trình Quản lý Thư viện**.

Hệ thống được xây dựng hoàn toàn bằng ngôn ngữ C++ (chuẩn C++14), vận hành trên nền tảng tệp nhị phân (`.bin`) và tệp văn bản (`.txt`, `.csv`) mà **không sử dụng bất kỳ hệ quản trị cơ sở dữ liệu (CSDL) nào**, kết hợp trọn vẹn 7 cấu trúc dữ liệu chuyên biệt (**Cây AVL, Cây BST, Bảng băm, Danh sách liên kết đơn, Mảng động, Đồ thị danh sách kề và Cây Trie**).

---

## 1. CẤU TRÚC MÃ NGUỒN & DỮ LIỆU TRONG REPOSITORY

Trong gói nộp bài (Repository), các tệp được tổ chức khoa học theo chuẩn yêu cầu đồ án:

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
├── data/                         # Thư mục chứa bộ dữ liệu mẫu gốc
│   ├── DataMacDinh/              # Bộ dữ liệu khởi tạo mặc định (50 sách, 20 độc giả, 30 phiếu)
│   │   ├── accounts.txt          # Danh sách 23 tài khoản (1 Admin, 2 Thủ thư, 20 Độc giả)
│   │   ├── MaThuThu.txt          # Danh sách mã xác nhận Admin cấp cho Thủ thư đăng ký
│   │   ├── dmSachisbnASC.bin     # Danh mục sách sắp xếp tăng dần theo ISBN
│   │   ├── dmSachisbnDESC.bin    # Danh mục sách sắp xếp giảm dần theo ISBN
│   │   ├── DocGia.bin            # Dữ liệu 20 độc giả (Hash Table)
│   │   ├── PhieuMuon.bin         # Dữ liệu 30 phiếu mượn (Singly Linked List)
│   │   ├── LichSuGD.bin          # Lịch sử 46 giao dịch mượn/trả (Dynamic Array)
│   │   └── log_giaodich.txt      # Nhật ký giao dịch dạng văn bản
│   └── bản data txt đối chiếu/   # Bộ tệp .txt gốc dùng để đối chiếu và nhập liệu
└── docs/                         # Thư mục lưu trữ tài liệu đặc tả (SRS), thiết kế & báo cáo
```

*(Lưu ý: Khi chương trình chạy, hệ thống sẽ tự động sinh ra 3 thư mục làm việc tại thư mục gốc là `DataMacDinh\`, `Backup\`, và `FileChuyenBiet\`)*.

---

## 2. HƯỚNG DẪN CÀI ĐẶT & BIÊN DỊCH CHƯƠNG TRÌNH

Thầy có thể biên dịch và chạy chương trình bằng một trong hai cách dưới đây:

### Cách 1: Chạy nhanh bằng `Makefile` (`nmake`) trên Developer PowerShell / Command Prompt (Khuyên dùng)

1. Mở **Developer PowerShell for VS** (hoặc **Developer Command Prompt for VS**) và di chuyển (`cd`) đến thư mục gốc `LibraryManagement/`.
2. Chạy lệnh biên dịch và khởi động chương trình:
   ```powershell
   nmake run
   ```
   *Lệnh này sẽ tự động sao chép bộ dữ liệu mẫu từ `data\DataMacDinh` sang thư mục làm việc `DataMacDinh\` (nếu chưa tồn tại), biên dịch toàn bộ mã nguồn trong `src\` với cờ `/std:c++14 /utf-8` và khởi chạy `LibraryManagement.exe`.*
3. Để dọn dẹp các tệp biên dịch tạm (`obj/`, `LibraryManagement.exe`, `build_x86.bat`) và các thư mục dữ liệu sinh ra trong quá trình chạy thử:
   ```powershell
   nmake clean
   ```

### Cách 2: Tạo Project trực tiếp trên Microsoft Visual Studio

1. Mở **Microsoft Visual Studio** $\rightarrow$ **Create a new project** $\rightarrow$ chọn **Empty Project (C++)** $\rightarrow$ đặt tên và nhấn **Create**.
2. Sao chép các tệp trong `include/` và `src/` vào thư mục Project, sau đó thêm vào **Header Files** và **Source Files** trong cửa sổ **Solution Explorer**.
3. Sao chép toàn bộ thư mục `data\DataMacDinh` dán vào thư mục làm việc của Project (`<Solution Name>/<Project Name>/DataMacDinh/`) để nạp sẵn 50 đầu sách, 20 độc giả và 30 phiếu mượn mẫu.
4. Nhấn **`Ctrl + F5`** để biên dịch và chạy chương trình.

---

## 3. THÔNG TIN ĐĂNG NHẬP & CƠ CHẾ PHÂN QUYỀN

Hệ thống hỗ trợ **3 vai trò người dùng** với màu sắc giao diện Console và phạm vi quyền hạn tách biệt:

| Vai trò | Tên đăng nhập (Username) | Mật khẩu (Password) | Định danh / CMND | Phạm vi quyền hạn |
| :--- | :--- | :--- | :--- | :--- |
| **Admin** *(Màu Đỏ sáng)* | `ManhNghia` | `doantinhoc2026` | `ADMIN` | **Toàn quyền quản trị:** Thêm/Xóa/Sửa dữ liệu, Xuất/Nhập `.bin`, Đo hiệu năng thuật toán, **Tạo mã xác nhận cấp cho Thủ thư đăng ký**. |
| **Thủ thư** *(Màu Xanh ngoc)* | `NDManh` | `manhmeo` | `THUTHU1` | **Nghiệp vụ thư viện:** Thêm/Sửa sách & độc giả, Lập phiếu mượn/trả, Thống kê & Xuất báo cáo. *(Không có quyền xóa dữ liệu gốc hoặc tạo mã Admin)*. |
| **Thủ thư** *(Màu Xanh ngoc)* | `LTNghia` | `Nghialazy` | `THUTHU2` | Tương tự quyền Thủ thư trên. |
| **Độc giả** *(Màu Xanh lá)* | `docgia1` *(hoặc CMND `001000000001`)* | `dg123` | `001000000001` | Tra cứu sách, nhận gợi ý sách cùng thể loại, xem/cập nhật liên hệ cá nhân, xem phiếu mượn & lịch sử của bản thân. |
| **Độc giả** *(Màu Xanh lá)* | `docgia2` – `docgia20` *(hoặc CMND `001000000002` – `001000000020`)* | Xem trong `accounts.txt` *(VD: `dg234`, `dg345`, `huy2026`...)* | `001000000002` – `001000000020` | Tương ứng đầy đủ 20 độc giả trong bộ dữ liệu mẫu. |

### Cơ chế Mã xác nhận đăng ký Thủ thư (`MaThuThu.txt`) & Sao lưu tự động (`Backup\`)
* **Quản lý mã xác nhận Admin (`DataMacDinh\MaThuThu.txt`):** Lưu theo định dạng `maAdminCap|trangThai(true/false)|maThuThuLienKet`. Mặc định có 3 mã: `TTmot` (`false` – đã dùng cho `THUTHU1`), `TT2` (`false` – đã dùng cho `THUTHU2`) và `TTba` (`true` – chưa dùng, có thể dùng để test chức năng đăng ký Thủ thư mới). Chỉ **Admin** mới có quyền tạo thêm mã mới trong menu quản trị (`Phím 5`).
* **Sao lưu tự động theo ngày (`Backup\`):**
  * Khi đăng nhập bằng **bất kỳ quyền nào (kể cả Độc giả)** hoặc ngay trước khi thực hiện **Đổi mật khẩu**, hệ thống tự động sao lưu `accounts.txt` sang `Backup\accounts_YYYY-MM-DD.txt` (tối đa 1 lần/ngày).
  * Khi đăng nhập bằng quyền **Admin** hoặc **Thủ thư**, hệ thống tự động sao lưu toàn bộ 8 tệp dữ liệu trong `DataMacDinh\` vào thư mục `Backup\`.

---

## 4. HƯỚNG DẪN VẬN HÀNH CÁC CHỨC NĂNG CHI TIẾT

### 4.1. Màn hình Đăng nhập (`DangNhap.h` / `DangNhap.cpp`)
* **`Phím 1` – Đăng nhập hệ thống:** Chọn vai trò (`1`: Admin, `2`: Thủ thư, `3`: Độc giả), nhập Username (riêng Độc giả có thể nhập trực tiếp số CMND) và Password.
* **`Phím 2` – Đăng ký tài khoản Độc giả:** Tạo tài khoản mới liên kết với số CMND/CCCD để tra cứu hồ sơ và phiếu mượn cá nhân.
* **`Phím 3` – Đăng ký tài khoản Thủ thư:** Yêu cầu nhập đúng mã xác nhận còn hiệu lực (`true`) do Admin cấp (ví dụ: `TTba`). Sau khi đăng ký thành công, mã đó tự động chuyển sang trạng thái `false` và gắn với định danh Thủ thư mới (`THUTHU3`,...).
* **`Phím 4` – Đổi mật khẩu:** Sao lưu tệp tài khoản hiện tại, cập nhật mật khẩu mới và lưu trực tiếp xuống `DataMacDinh\accounts.txt`.
* **`Phím 0` – Thoát chương trình:** Tự động lưu toàn bộ dữ liệu và đóng ứng dụng an toàn.

### 4.2. Phân hệ Quản lý Sách (`QuanLySach.h` / `QuanLySach.cpp`)
Dữ liệu sách được lưu trữ trên **Cây cân bằng AVL** (khóa là `ISBN`) và đồng bộ xuống 2 tệp `dmSachisbnASC.bin` và `dmSachisbnDESC.bin`.
* **Menu Admin / Thủ thư:**
  1. **Thêm sách mới (`Phím 1`):** Nhập `ISBN` (chỉ gồm chữ số, tối đa 13 ký tự, duy nhất), `Tên sách`, `Tác giả`, `Thể loại`, `Năm xuất bản`, `Số lượng`.
  2. **Xóa sách theo ISBN (`Phím 2` – Chỉ Admin):** Xóa đầu sách khỏi cây AVL và tự động cân bằng lại cây.
  3. **Sửa thông tin sách (`Phím 3`):** Nhập mã `ISBN` cần sửa; nhấn **`Enter`** tại các trường không muốn thay đổi.
  4. **Tìm sách theo mã ISBN (`Phím 4`):** Tìm kiếm nhị phân trên cây AVL với độ phức tạp $O(\log n)$.
  5. **In danh mục sách (`Phím 5`):** Chuyển dữ liệu sang **Cây BST** và duyệt trung thứ tự (In-order) để hiển thị danh mục tăng dần theo `ISBN`.
  6. **Tìm theo tiền tố tên sách (`Phím 6` – Autocomplete):** Dựng **Cây Trie** (không phân biệt hoa/thường) để liệt kê nhanh tất cả đầu sách có tiền tố trùng khớp.
  7. **Gợi ý sách cùng thể loại (`Phím 7`):** Xây dựng **Đồ thị vô hướng (Danh sách kề)** kết nối các sách cùng thể loại và duyệt theo thuật toán **`1` (BFS)** hoặc **`2` (DFS)**.
  8. **Xuất / Nhập danh mục sách ra tệp `.txt` (`Phím 8` & `Phím 9`):** Thao tác tại thư mục `FileChuyenBiet\` (mặc định `DanhMucSach.txt`), định dạng: `ISBN|TenSach|TacGia|TheLoai|NamXB|SoLuong`.
  9. **Xuất / Nhập tệp nhị phân thủ công (`Phím 10` & `Phím 11` – Chỉ Admin):** Sao xuất hoặc khôi phục dữ liệu sách từ `FileChuyenBiet\`.
* *(Tài khoản **Độc giả** có 4 chức năng tra cứu và nhận gợi ý sách).*

### 4.3. Phân hệ Quản lý Độc giả (`QuanLyDocGia.h` / `QuanLyDocGia.cpp`)
Hồ sơ độc giả được tổ chức bằng **Bảng băm (Hash Table)** với khóa băm là số `CMND` và xử lý va chạm bằng phương pháp nối kết trực tiếp (**Separate Chaining**).
* **Menu Admin / Thủ thư:**
  1. **Thêm độc giả mới (`Phím 1`):** Nhập `CMND` (chỉ gồm số, tối đa 15 ký tự, duy nhất), `Họ tên`, `Email`, `SĐT` và `Loại thẻ` (`Sinh vien`, `Giang vien`, `VIP`).
  2. **Xóa độc giả theo CMND (`Phím 2` – Chỉ Admin):** Từ chối xóa nếu độc giả đang giữ sách chưa trả.
  3. **Sửa thông tin độc giả (`Phím 3`):** Nhập `CMND` cần sửa; nhấn **`Enter`** để giữ nguyên thông tin cũ.
  4. **Tìm độc giả theo CMND (`Phím 4`):** Truy xuất trực tiếp qua bảng băm với độ phức tạp trung bình $O(1)$.
  5. **In danh sách độc giả (`Phím 5`):** Hiển thị toàn bộ độc giả đang quản lý.
  6. **Thống kê độc giả theo loại thẻ (`Phím 6`):** Đếm số lượng độc giả theo từng loại thẻ.
  7. **So sánh hiệu năng tìm kiếm (`Phím 7` – Chỉ Admin):** Thực nghiệm 100.000 lần truy vấn để đo thời gian (ms) giữa **Bảng băm** và **Tìm kiếm tuần tự**.
  8. **Xuất / Nhập tệp nhị phân (`Phím 8` & `Phím 9` – Chỉ Admin):** Lưu/nạp dữ liệu độc giả tại thư mục `FileChuyenBiet\`.
* *(Tài khoản **Độc giả** có thể xem hồ sơ cá nhân và tự cập nhật Email/SĐT).*

### 4.4. Phân hệ Mượn – Trả sách (`MuonTra.h` / `MuonTra.cpp`)
Danh sách phiếu mượn được lưu trữ bằng **Danh sách liên kết đơn**, lịch sử giao dịch lưu trong **Mảng động** (tự động nhân đôi sức chứa khi đầy) và ghi nhật ký văn bản vào `DataMacDinh\log_giaodich.txt`.
* **Quy tắc nghiệp vụ:**
  * Định dạng ngày tháng nhập vào là số nguyên 8 chữ số **`YYYYMMDD`** (ví dụ: `20261215`).
  * **Kiểm tra ràng buộc khi mượn:** Từ chối lập phiếu nếu độc giả đang có sách quá hạn chưa trả, đã mượn đạt tối đa 5 cuốn, hoặc đầu sách trong kho đã hết (`SoLuong <= 0`).
  * **Tính tiền phạt quá hạn:** Nếu ngày trả thực tế trễ hơn ngày hẹn trả:
    $$\text{Tiền phạt} = (\text{Ngày trả thực tế} - \text{Ngày hẹn trả}) \times 5.000\text{ VNĐ}$$
* **Các chức năng chính:**
  1. **Lập phiếu mượn sách (`Phím 1`):** Nhập `Mã phiếu` (ví dụ: `PM031`), `CMND` độc giả, `ISBN` sách, `Ngày mượn` và `Ngày hẹn trả`. Số lượng sách trong kho tự động giảm đi `1`.
  2. **Trả sách & Tính tiền phạt (`Phím 2`):** Nhập `Mã phiếu` đang mượn (ví dụ: `PM003`, `PM005`, `PM008` trong dữ liệu mẫu) và `Ngày trả thực tế`. Hệ thống tự động tính tiền phạt và cộng trả `1` cuốn vào kho.
  3. **Xem danh sách phiếu mượn (`Phím 3`) & Xem lịch sử giao dịch (`Phím 4`).**
  4. **Thống kê tổng quan mượn – trả (`Phím 5`):** Thống kê tổng số phiếu, số phiếu đang mượn, số phiếu đã trả và tổng tiền phạt thu được.
  5. **Xuất / Nhập tệp phiếu mượn (`Phím 6` & `Phím 7` – Chỉ Admin):** Thao tác tệp `.bin` tại `FileChuyenBiet\`.
* *(Tài khoản **Độc giả** có thể xem danh sách phiếu mượn và lịch sử giao dịch của riêng mình).*

### 4.5. Phân hệ Thống kê – Báo cáo (`ThongKeBaoCao.h` / `ThongKeBaoCao.cpp`)
Tổng hợp dữ liệu trực tiếp từ lịch sử giao dịch, cây AVL sách và bảng băm độc giả:
1. **Thống kê lượt mượn theo tháng (`Phím 1`):** Xuất ra `FileChuyenBiet\TK_LuotMuon_Thang.txt`.
2. **Thống kê lượt mượn theo thể loại (`Phím 2`):** Xuất ra `FileChuyenBiet\TK_LuotMuon_TheLoai.txt`.
3. **Thống kê lượt mượn theo độc giả (`Phím 3` – Admin/Thủ thư):** Xuất ra `FileChuyenBiet\TK_LuotMuon_DocGia.txt`.
4. **Top 10 sách được mượn nhiều nhất (`Phím 4`):** Xuất ra `FileChuyenBiet\Top10_SachMuon.txt`.
5. **Top 10 độc giả mượn nhiều nhất (`Phím 5` – Admin/Thủ thư):** Xuất ra `FileChuyenBiet\Top10_DocGiaMuon.txt`.
6. **Xuất báo cáo tổng hợp `.txt` (`Phím 6` – Admin/Thủ thư):** Xuất báo cáo đầy đủ 6 mục ra `FileChuyenBiet\BaoCao_ThuVien.txt`.
7. **Xuất báo cáo tổng hợp `.csv` (`Phím 7` – Admin/Thủ thư):** Xuất tệp định dạng UTF-8 có BOM (`FileChuyenBiet\BaoCao_ThuVien.csv`) mở trực tiếp trên Microsoft Excel không bị lỗi font tiếng Việt.

---

## 5. LƯU Ý KHI KẾT THÚC PHIÊN LÀM VIỆC

* Khi chọn **`Phím 0` (Lưu tất cả dữ liệu & Thoát chương trình)** tại menu chính, hệ thống sẽ tự động ghi đè cập nhật toàn bộ dữ liệu mới nhất vào thư mục `DataMacDinh\` (bao gồm cả `accounts.txt` và `MaThuThu.txt`), cập nhật lại các tệp báo cáo trong `FileChuyenBiet\` và giải phóng toàn bộ bộ nhớ động.
* Để khôi phục lại nguyên trạng bộ dữ liệu mẫu ban đầu sau khi kiểm thử, Thầy chỉ cần chạy `nmake clean` rồi `nmake run` (hoặc chép đè thư mục `data\DataMacDinh\` vào `DataMacDinh\`).