#include "DangNhap.h"
#include "QuanLySach.h"
#include "QuanLyDocGia.h"
#include "MuonTra.h"
#include "ThongKeBaoCao.h"

// Sao luu 1 lan trong ngay cho toan bo file mac dinh khi dang nhap quyen co chuc nang chinh sua
void saoLuuKhiDangNhapCoQuyenChinhSua(int quyen, const QuanLyTaiKhoan& qlTK, const QuanLyDocGia& qlDocGia, const QuanLyMuonTra& qlMuonTra) {
    if (quyen == QUYEN_ADMIN || quyen == QUYEN_THU_THU) {
        saoLuuToanBoHeThongTheoNgay();
        saoLuuTatCaFileSachTheoNgay();
        qlDocGia.saoLuuTheoNgay();
        qlMuonTra.saoLuuTheoNgay();
        qlTK.saoLuuTaiKhoanTheoNgay();
    }
}

int main()
{
    system("cls");
    khoiTaoThuMucHeThong();

    // Khoi tao cac module quan ly (luu file mac dinh trong thu muc DataMacDinh\)
    QuanLyTaiKhoan qlTK("DataMacDinh\\accounts.txt", "DataMacDinh\\MaThuThu.txt");
    AVLSach dmsach = NULL;
    QuanLyDocGia qlDocGia("DataMacDinh\\DocGia.bin");
    QuanLyMuonTra qlMuonTra("DataMacDinh\\PhieuMuon.bin", "DataMacDinh\\LichSuGD.bin", "DataMacDinh\\log_giaodich.txt");
    QuanLyThongKeBaoCao qlThongKe;

    // Tu dong nap du lieu tu thu muc DataMacDinh khi khoi dong
    cout << "========================================================\n";
    cout << "       DANG KHOI DONG HE THONG & NAP DU LIEU...         \n";
    cout << "========================================================\n";
    qlTK.docFileTaiKhoan();
    qlTK.docFileMaThuThu();
    dmsach = tuDongKhoiDongDuLieuSach();
    qlDocGia.tuDongKhoiDongDuLieu();
    qlMuonTra.tuDongKhoiDongDuLieu();

    // Vong lap phien lam viec (Dang nhap -> Menu theo quyen -> Dang xuat / Thoat)
    bool chayChuongTrinh = true;
    int quyenCuoi = QUYEN_CHUA_DANG_NHAP;

    while (chayChuongTrinh) {
        if (!qlTK.MenuDangNhap()) {
            chayChuongTrinh = false;
            break;
        }

        int quyen = qlTK.layQuyenHienTai();
        quyenCuoi = quyen;
        string user = qlTK.layUsernameHienTai();
        string cmnd = qlTK.layCMNDHienTai();

        // Sao luu toan bo file mac dinh 1 lan duy nhat trong ngay khi dang nhap Admin/Thu thu
        saoLuuKhiDangNhapCoQuyenChinhSua(quyen, qlTK, qlDocGia, qlMuonTra);

        int chon;
        do {
            datMauTheoQuyen(quyen);
            cout << "\n+====================================================+\n";
            cout << "|            HE THONG QUAN LY THU VIEN               |\n";
            cout << "|  Tai khoan: " << left << setw(15) << user
                << " | Quyen: " << setw(14) << qlTK.layTenQuyen(quyen) << "|\n";
            cout << "+====================================================+\n";

            if (quyen == QUYEN_ADMIN) {
                cout << "|  1. Quan ly sach (Toan quyen)                      |\n";
                cout << "|  2. Quan ly doc gia (Toan quyen)                   |\n";
                cout << "|  3. Quan ly muon - tra sach (Toan quyen)           |\n";
                cout << "|  4. Thong ke - Bao cao                             |\n";
                cout << "|  5. Tao ma xac nhan dang ky Thu thu                |\n";
                cout << "|  6. Dang ky tai khoan Thu thu moi                  |\n";
                cout << "|  7. Doi mat khau tai khoan                         |\n";
                cout << "|  8. Dang xuat                                      |\n";
                cout << "|  0. Luu tat ca du lieu & Thoat chuong trinh        |\n";
            }
            else if (quyen == QUYEN_THU_THU) {
                cout << "|  1. Quan ly sach (Them / Sua / Tra cuu / TXT)      |\n";
                cout << "|  2. Quan ly doc gia (Cap the / Sua / Tra cuu)      |\n";
                cout << "|  3. Nghiep vu muon - tra sach                      |\n";
                cout << "|  4. Thong ke - Bao cao                             |\n";
                cout << "|  5. Doi mat khau tai khoan                         |\n";
                cout << "|  6. Dang xuat                                      |\n";
                cout << "|  0. Luu tat ca du lieu & Thoat chuong trinh        |\n";
            }
            else {
                cout << "|  1. Tra cuu sach & Goi y sach cung the loai        |\n";
                cout << "|  2. Ho so doc gia ca nhan                          |\n";
                cout << "|  3. Xem phieu muon & Lich su giao dich cua toi     |\n";
                cout << "|  4. Xem thong ke sach noi bat                      |\n";
                cout << "|  5. Doi mat khau tai khoan                         |\n";
                cout << "|  6. Dang xuat                                      |\n";
                cout << "|  0. Luu du lieu & Thoat chuong trinh               |\n";
            }
            cout << "+====================================================+\n";
            cout << " Nhap lua chon: ";
            if (!(cin >> chon)) {
                cin.clear();
                cin.ignore(10000, '\n');
                chon = -1;
            }
            else {
                cin.ignore(10000, '\n');
            }

            if (quyen == QUYEN_ADMIN) {
                switch (chon) {
                case 1:
                    MenuQuanLySach(dmsach, quyen);
                    break;
                case 2:
                    qlDocGia.MenuQuanLyDocGia(qlMuonTra, quyen, cmnd);
                    break;
                case 3:
                    qlMuonTra.MenuMuonTra(qlDocGia, dmsach, quyen, cmnd);
                    break;
                case 4:
                    qlThongKe.MenuThongKeBaoCao(qlMuonTra, qlDocGia, dmsach, quyen);
                    break;
                case 5:
                    qlTK.taoMaAdminChoThuThu();
                    break;
                case 6:
                    qlTK.dangKyThuThu();
                    break;
                case 7:
                    qlTK.doiMatKhau();
                    break;
                case 8:
                    qlTK.dangXuat();
                    chon = 0;
                    break;
                case 0:
                    chayChuongTrinh = false;
                    break;
                default:
                    cout << "  [!] Lua chon khong hop le!\n";
                }
            }
            else if (quyen == QUYEN_THU_THU) {
                switch (chon) {
                case 1:
                    MenuQuanLySach(dmsach, quyen);
                    break;
                case 2:
                    qlDocGia.MenuQuanLyDocGia(qlMuonTra, quyen, cmnd);
                    break;
                case 3:
                    qlMuonTra.MenuMuonTra(qlDocGia, dmsach, quyen, cmnd);
                    break;
                case 4:
                    qlThongKe.MenuThongKeBaoCao(qlMuonTra, qlDocGia, dmsach, quyen);
                    break;
                case 5:
                    qlTK.doiMatKhau();
                    break;
                case 6:
                    qlTK.dangXuat();
                    chon = 0;
                    break;
                case 0:
                    chayChuongTrinh = false;
                    break;
                default:
                    cout << "  [!] Lua chon khong hop le!\n";
                }
            }
            else {
                switch (chon) {
                case 1:
                    MenuQuanLySach(dmsach, quyen);
                    break;
                case 2:
                    qlDocGia.MenuQuanLyDocGia(qlMuonTra, quyen, cmnd);
                    break;
                case 3:
                    qlMuonTra.MenuMuonTra(qlDocGia, dmsach, quyen, cmnd);
                    break;
                case 4:
                    qlThongKe.MenuThongKeBaoCao(qlMuonTra, qlDocGia, dmsach, quyen);
                    break;
                case 5:
                    qlTK.doiMatKhau();
                    break;
                case 6:
                    qlTK.dangXuat();
                    chon = 0;
                    break;
                case 0:
                    chayChuongTrinh = false;
                    break;
                default:
                    cout << "  [!] Lua chon khong hop le!\n";
                }
            }

        } while (chon != 0);
    }

    // Tu dong luu toan bo du lieu, cap nhat bao cao & giai phong bo nho truoc khi thoat
    khoiPhucMauMacDinh();
    if (dmsach != NULL) {
        xuatFile(dmsach, FILE_SACH_ASC_MAC_DINH, FILE_SACH_DESC_MAC_DINH, true);
    }
    qlDocGia.tuDongLuuDuLieu();
    qlMuonTra.tuDongLuuDuLieu();
    qlTK.ghiFileTaiKhoan();
    qlTK.ghiFileMaThuThu();
    if (quyenCuoi == QUYEN_ADMIN || quyenCuoi == QUYEN_THU_THU) {
        qlThongKe.tuDongCapNhatTatCaBaoCao(qlMuonTra, qlDocGia, dmsach);
    }
    giaiPhong(dmsach);

    cout << "\n [OK] Da luu toan bo du lieu. Tam biet!\n";
    return 0;
}