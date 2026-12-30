// JUDUL: Sistem Penjadwalan Ruangan (RUANGKELAS)
// Author: Nico Tsaqif Ramadhanu Al Habib

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// KAMUS
const int HARI = 6, SESI = 4, MAXFAS = 15, MAXRUANG = 100;
int y, z, x, i, h, s, p;
int pilihan, pilEdit, pilHapus, pilihanRuang, idxEdit, noFas;
int jmlfas, jmlruang, jmlPesan, jmlAktif;
int totalPakai, pakai, idxMax, maxSlot;
double persen, totalPersen;
string fasCari;
char lanjut, pilKembali;
bool ruanganValid, ok, ada;

struct Ruangan {
    string nama, fasilitas[MAXFAS];
    int kode, kapasitas, jumlahFasilitas;
    int jumlahTiapFasilitas[MAXFAS];
    int status[HARI][SESI]; // 0 = kosong, 1 = terpakai
    bool aktif;             // true = aktif, false = dihapus logis
};
struct Jadwal {
    string namaPeminjam;
    int kodeRuang, hari, sesi, peserta;
};
Ruangan ru[MAXRUANG];
Ruangan terpadat;
Jadwal Jad[MAXRUANG * HARI * SESI];

// DESKRIPSI
string namaHari(int noHari) {
    if (noHari == 1) return "Senin";
    if (noHari == 2) return "Selasa";
    if (noHari == 3) return "Rabu";
    if (noHari == 4) return "Kamis";
    if (noHari == 5) return "Jumat";
    if (noHari == 6) return "Sabtu";
    return "-";
}
int hitungTerpakai(Ruangan r) {
    int hh = 0, total = 0;
    while (hh < HARI) {
        int ss = 0;
        while (ss < SESI) {
            if (r.status[hh][ss] == 1) total++;
            ss++;
        }
        hh++;
    }
    return total;
}
Ruangan ambilTerpadat() { // fungsi return 1 ADT
    i = 0; idxMax = -1; maxSlot = -1;
    while (i < jmlruang) {
        if (ru[i].aktif && hitungTerpakai(ru[i]) > maxSlot) {
            maxSlot = hitungTerpakai(ru[i]);
            idxMax = i;
        }
        i++;
    }
    return ru[idxMax];
}
void tunggu() {
    do {
        cout << "\nKetik y untuk kembali...";
        cin >> pilKembali;
        cin.ignore();
    } while (pilKembali != 'y' && pilKembali != 'Y');
}
int hitungAktif() {
    jmlAktif = 0; i = 0;
    while (i < jmlruang) {
        if (ru[i].aktif)
            jmlAktif++;
        i++;
    }
    return jmlAktif;
}
bool listRuang(bool statusAktif) {
    bool ketemu = false; i = 0;
    while (i < jmlruang) {
        if (ru[i].aktif == statusAktif) {
            cout << ru[i].kode << ". " << ru[i].nama << " (Kap: " << ru[i].kapasitas << ")\n";
            ketemu = true;
        }
        i++;
    }
    return ketemu;
}
bool pilihIdx(string pesan, int maks) {
    cout << pesan << " (1-" << maks << ") = ";
    cin >> idxEdit;
    cin.ignore();
    if (idxEdit < 1 || idxEdit > maks) {
        cout << "Nomor tidak ditemukan!\n";
        return false;
    }
    idxEdit--;
    return true;
}
void inputHariSesi() {
    cout << "\nHari: 1=Senin 2=Selasa 3=Rabu 4=Kamis 5=Jumat 6=Sabtu\n";
    do {
        cout << "Hari (1-" << HARI << "): ";
        cin >> h;
        cin.ignore();
    } while (h < 1 || h > HARI);
    do {
        cout << "Sesi (1-" << SESI << "): ";
        cin >> s;
        cin.ignore();
    } while (s < 1 || s > SESI);
}
void inputPeserta() {
    do {
        cout << "Jumlah peserta: ";
        cin >> p;
        cin.ignore();
    } while (p <= 0);
}
// [Menu 1] Tambah ruangan dan fasilitas
void tambahDataRuangan() {
    do {
        if (x >= MAXRUANG) {
            cout << "Data ruangan penuh!\n";
            break;
        }
        do {
            cout << "Nama ruangan = ";
            getline(cin, ru[x].nama);
        } while (ru[x].nama == "" || ru[x].nama == " ");
        do {
            cout << "Kapasitas = ";
            cin >> ru[x].kapasitas;
        } while (ru[x].kapasitas <= 0);
        ru[x].kode = x + 1; ru[x].aktif = true;
        cout << "Kode ruangan = " << ru[x].kode << "\n";
        do {
            cout << "Jumlah fasilitas (0-" << MAXFAS << ") = ";
            cin >> jmlfas;
        } while (jmlfas < 0 || jmlfas > MAXFAS);
        cin.ignore();
        ru[x].jumlahFasilitas = jmlfas; y = 0;
        while (y < jmlfas) {
            cout << "Fasilitas ke-" << (y + 1) << " = ";
            getline(cin, ru[x].fasilitas[y]);
            cout << "Jumlah = ";
            cin >> ru[x].jumlahTiapFasilitas[y];
            cin.ignore();
            y++;
        }
        x++;
        jmlruang = x;
        cout << "Tambah lagi? (Y/T): ";
        cin >> lanjut;
        cin.ignore();
    } while (lanjut == 'Y' || lanjut == 'y');
}
// [Menu 2] Tampil tabel ruangan aktif
void tampilDataRuangan() {
    if (hitungAktif() == 0) {
        cout << "\nBelum ada data ruangan aktif!\n";
        tunggu(); return;
    }
    cout << "========================================================\n"
         << "                    DATA " << jmlAktif << " RUANGAN\n"
         << "========================================================\n"
         << left << setw(6) << "Kode" << setw(16) << "Nama" << setw(13) << "Kapasitas"
         << setw(16) << "Fasilitas" << setw(4) << "Jml"
         << "\n--------------------------------------------------------\n";
    z = 0;
    while (z < jmlruang) {
        if (ru[z].aktif) {
            cout << left << setw(6) << ru[z].kode
                 << setw(16) << ru[z].nama << setw(13) << ru[z].kapasitas;
            y = 0;
            while (y < ru[z].jumlahFasilitas) {
                if (y > 0)
                    cout << setw(35) << "";
                cout << setw(16) << ru[z].fasilitas[y]
                     << setw(4) << ru[z].jumlahTiapFasilitas[y] << "\n";
                y++;
            }
            if (ru[z].jumlahFasilitas == 0)
                cout << setw(16) << "-" << setw(4) << "-" << "\n";
        }
        z++;
    }
    tunggu();
}
// [Menu 3] Edit data ruangan aktif
void editDataRuangan() {
    if (hitungAktif() == 0) {
        cout << "Belum ada ruangan aktif!\n";
        return;
    }
    if (!pilihIdx("Kode ruangan", jmlruang) || !ru[idxEdit].aktif)
        return;
    do {
        cout << "\nEdit " << ru[idxEdit].nama
             << "\n1.Nama 2.Kapasitas 3.Fasilitas 4.Jumlah 5.Kembali\nPilih: ";
        cin >> pilEdit;
        cin.ignore();
        if (pilEdit == 1) {
            cout << "Nama baru = ";
            getline(cin, ru[idxEdit].nama);
        } else if (pilEdit == 2) {
            cout << "Kapasitas baru = ";
            cin >> ru[idxEdit].kapasitas;
            cin.ignore();
        } else if (pilEdit == 3 || pilEdit == 4) {
            if (ru[idxEdit].jumlahFasilitas == 0) {
                cout << "Belum punya fasilitas!\n";
                continue;
            }
            cout << "No fasilitas (1-" << ru[idxEdit].jumlahFasilitas << ") = ";
            cin >> noFas;
            cin.ignore();
            if (noFas < 1 || noFas > ru[idxEdit].jumlahFasilitas) {
                cout << "Nomor tidak valid!\n";
                continue;
            }
            if (pilEdit == 3) {
                cout << "Fasilitas baru = ";
                getline(cin, ru[idxEdit].fasilitas[noFas - 1]);
            } else {
                cout << "Jumlah baru = ";
                cin >> ru[idxEdit].jumlahTiapFasilitas[noFas - 1];
                cin.ignore();
            }
        } else if (pilEdit != 5) {
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilEdit != 5);
}
// [Menu 4] Hapus logis & aktifkan ulang ruangan
void hapusDataRuangan() {
    if (jmlruang == 0) {
        cout << "Belum ada data ruangan!\n";
        return;
    }
    do {
        cout << "\n1.Nonaktifkan  2.Aktifkan ulang  3.Kembali\nPilih: ";
        cin >> pilHapus;
        cin.ignore();
        if (pilHapus == 1 || pilHapus == 2) {
            bool target = (pilHapus == 1);
            if (!listRuang(target)) {
                cout << "Daftar kosong!\n";
                continue;
            }
            if (!pilihIdx("Kode ruangan", jmlruang) || ru[idxEdit].aktif != target)
                continue;
            cout << "Konfirmasi " << ru[idxEdit].nama << "? (Y/T): ";
            cin >> lanjut;
            cin.ignore();
            if (lanjut == 'Y' || lanjut == 'y') {
                ru[idxEdit].aktif = !target; // hapus logis tanpa jmlruang--
                cout << "Status berhasil diubah!\n";
            }
        } else if (pilHapus != 3) {
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilHapus != 3);
}
// [Menu 5] Input pemesanan ruang
void inputPemesanan() {
    if (hitungAktif() == 0 || jmlPesan >= MAXRUANG * HARI * SESI) {
        cout << "Tidak ada ruang aktif atau jadwal penuh!\n";
        return;
    }
    cout << "\nNama Peminjam: ";
    getline(cin, Jad[jmlPesan].namaPeminjam);
    ruanganValid = false;
    while (!ruanganValid) {
        listRuang(true);
        cout << "Pilih nomor ruangan: ";
        cin >> pilihanRuang;
        cin.ignore();
        if (pilihanRuang >= 1 && pilihanRuang <= jmlruang && ru[pilihanRuang - 1].aktif)
            ruanganValid = true;
        else
            cout << "Ruangan tidak valid!\n";
    }
    inputHariSesi();
    inputPeserta();
    if (ru[pilihanRuang - 1].status[h - 1][s - 1] == 1)
        cout << "DITOLAK: Jadwal bentrok!\n";
    else if (p > ru[pilihanRuang - 1].kapasitas)
        cout << "DITOLAK: Kapasitas kurang!\n";
    else {
        ru[pilihanRuang - 1].status[h - 1][s - 1] = 1;
        Jad[jmlPesan].kodeRuang = ru[pilihanRuang - 1].kode;
        Jad[jmlPesan].hari = h; Jad[jmlPesan].sesi = s; Jad[jmlPesan].peserta = p;
        jmlPesan++;
        cout << "Pemesanan berhasil! (ID: " << jmlPesan << ")\n";
    }
    tunggu();
}
// [Menu 6] Tampil tabel pemesanan
void tampilPemesanan() {
    if (jmlPesan == 0) {
        cout << "\nBelum ada pemesanan!\n";
        tunggu(); return;
    }
    cout << "========================================================\n"
         << "                  DATA " << jmlPesan << " PEMESANAN\n"
         << "========================================================\n"
         << left << setw(4) << "ID" << setw(16) << "Peminjam" << setw(14) << "Ruangan"
         << setw(8) << "Hari" << setw(6) << "Sesi" << setw(8) << "Peserta"
         << "\n--------------------------------------------------------\n";
    z = 0;
    while (z < jmlPesan) {
        cout << left << setw(4) << (z + 1) << setw(16) << Jad[z].namaPeminjam
             << setw(14) << ru[Jad[z].kodeRuang - 1].nama
             << setw(8) << Jad[z].hari << setw(6) << Jad[z].sesi
             << setw(8) << Jad[z].peserta << "\n";
        z++;
    }
    tunggu();
}
// [Menu 7] Edit pemesanan (cek slot baru dulu sebelum lepas slot lama)
void editPemesanan() {
    if (jmlPesan == 0) {
        cout << "\nBelum ada pemesanan!\n";
        tunggu(); return;
    }
    if (!pilihIdx("ID pemesanan", jmlPesan))
        return;
    do {
        cout << "\nEdit " << Jad[idxEdit].namaPeminjam
             << "\n1.Nama 2.Ruangan 3.Hari&Sesi 4.Peserta 5.Kembali\nPilih: ";
        cin >> pilEdit;
        cin.ignore();
        if (pilEdit == 1) {
            cout << "Nama baru = ";
            getline(cin, Jad[idxEdit].namaPeminjam);
        } else if (pilEdit == 2) {
            listRuang(true);
            cout << "No ruangan baru = ";
            cin >> pilihanRuang;
            cin.ignore();
            h = Jad[idxEdit].hari;
            s = Jad[idxEdit].sesi;
            if (pilihanRuang < 1 || pilihanRuang > jmlruang || !ru[pilihanRuang - 1].aktif)
                cout << "Ruangan tidak valid!\n";
            else if (ru[pilihanRuang - 1].status[h - 1][s - 1] == 1)
                cout << "DITOLAK: Jadwal bentrok!\n";
            else if (Jad[idxEdit].peserta > ru[pilihanRuang - 1].kapasitas)
                cout << "DITOLAK: Kapasitas kurang!\n";
            else {
                ru[Jad[idxEdit].kodeRuang - 1].status[h - 1][s - 1] = 0;
                ru[pilihanRuang - 1].status[h - 1][s - 1] = 1;
                Jad[idxEdit].kodeRuang = ru[pilihanRuang - 1].kode;
                cout << "Ruangan diubah!\n";
            }
        } else if (pilEdit == 3) {
            inputHariSesi();
            pilihanRuang = Jad[idxEdit].kodeRuang;
            if (ru[pilihanRuang - 1].status[h - 1][s - 1] == 1)
                cout << "DITOLAK: Jadwal bentrok!\n";
            else {
                ru[pilihanRuang - 1].status[Jad[idxEdit].hari - 1][Jad[idxEdit].sesi - 1] = 0;
                ru[pilihanRuang - 1].status[h - 1][s - 1] = 1;
                Jad[idxEdit].hari = h;
                Jad[idxEdit].sesi = s;
                cout << "Hari & sesi diubah!\n";
            }
        } else if (pilEdit == 4) {
            inputPeserta();
            if (p > ru[Jad[idxEdit].kodeRuang - 1].kapasitas)
                cout << "DITOLAK: Kapasitas kurang!\n";
            else
                Jad[idxEdit].peserta = p;
        } else if (pilEdit != 5) {
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilEdit != 5);
}
// [Menu 8] Hapus pemesanan (kosongkan slot 2D & geser elemen Jad[])
void hapusPemesanan() {
    if (jmlPesan == 0) {
        cout << "\nBelum ada pemesanan!\n";
        tunggu(); return;
    }
    if (!pilihIdx("ID pemesanan dihapus", jmlPesan))
        return;
    cout << "Yakin hapus " << Jad[idxEdit].namaPeminjam << "? (Y/T): ";
    cin >> lanjut;
    cin.ignore();
    if (lanjut == 'Y' || lanjut == 'y') {
        ru[Jad[idxEdit].kodeRuang - 1].status[Jad[idxEdit].hari - 1][Jad[idxEdit].sesi - 1] = 0;
        i = idxEdit;
        while (i < jmlPesan - 1) {
            Jad[i] = Jad[i + 1]; i++;
        }
        jmlPesan--;
        cout << "Pemesanan dihapus & jadwal kosong kembali!\n";
    }
    tunggu();
}
// [Menu 9] Cari ruang kosong menurut hari dan sesi (Poin 04)
void cariRuangKosong() {
    if (hitungAktif() == 0) {
        cout << "\nBelum ada ruangan aktif!\n";
        tunggu(); return;
    }
    inputHariSesi();
    cout << "\nRuang kosong pada " << namaHari(h) << " Sesi " << s << ":\n";
    ada = false; z = 0;
    while (z < jmlruang) {
        if (ru[z].aktif && ru[z].status[h - 1][s - 1] == 0) {
            cout << "- Kode " << ru[z].kode << " | " << ru[z].nama
                 << " (Kap: " << ru[z].kapasitas << ")\n";
            ada = true;
        }
        z++;
    }
    if (!ada)
        cout << "Tidak ada ruang kosong di hari dan sesi tersebut.\n";
    tunggu();
}
// [Menu 10] Hitung tingkat penggunaan ruang (Poin 05)
void analisisPenggunaan() {
    if (hitungAktif() == 0) {
        cout << "\nBelum ada ruangan aktif!\n";
        tunggu(); return;
    }
    totalPakai = 0; totalPersen = 0;
    cout << "\n==== TINGKAT PENGGUNAAN RUANG ====\n"
         << left << setw(6) << "Kode" << setw(16) << "Nama"
         << setw(12) << "Terpakai" << "Persen\n";
    z = 0;
    while (z < jmlruang) {
        if (ru[z].aktif) {
            pakai = hitungTerpakai(ru[z]);
            persen = (pakai * 100.0) / (HARI * SESI);
            totalPakai += pakai;
            totalPersen += persen;
            cout << left << setw(6) << ru[z].kode << setw(16) << ru[z].nama
                 << pakai << "/" << setw(10) << (HARI * SESI)
                 << fixed << setprecision(1) << persen << "%\n";
        }
        z++;
    }
    terpadat = ambilTerpadat();
    cout << "Total terpakai : " << totalPakai << "\n"
         << "Rata-rata      : " << fixed << setprecision(1) << (totalPersen / jmlAktif) << "%\n"
         << "Terpadat       : " << terpadat.nama << " ("
         << fixed << setprecision(1) << ((hitungTerpakai(terpadat) * 100.0) / (HARI * SESI)) << "%)\n";
    tunggu();
}
// [Menu 9] Inovasi & Analisis (sub-menu: Ruang Kosong, Penggunaan, Rekomendasi, Peta 2D)
void menuInovasi() {
    if (hitungAktif() == 0) {
        cout << "\nBelum ada ruangan aktif!\n";
        tunggu(); return;
    }
    do {
        cout << "\n==== INOVASI & ANALISIS ====\n"
             << "1.Cari Ruang Kosong  2.Tingkat Penggunaan\n"
             << "3.Rekomendasi Ruang  4.Peta Jadwal 2D (. / #)  5.Kembali\nPilih: ";
        cin >> pilEdit;
        cin.ignore();
        if (pilEdit == 1) {
            cariRuangKosong();
        } else if (pilEdit == 2) {
            analisisPenggunaan();
        } else if (pilEdit == 3) {
            inputHariSesi();
            inputPeserta();
            cout << "Fasilitas wajib (Enter jika bebas): ";
            getline(cin, fasCari);
            ada = false; z = 0;
            while (z < jmlruang) {
                if (ru[z].aktif && ru[z].status[h - 1][s - 1] == 0 && ru[z].kapasitas >= p) {
                    ok = (fasCari == ""); y = 0;
                    while (y < ru[z].jumlahFasilitas) {
                        if (ru[z].fasilitas[y] == fasCari) ok = true;
                        y++;
                    }
                    if (ok) {
                        cout << "REKOMENDASI -> " << ru[z].kode << " | " << ru[z].nama
                             << " (Kap: " << ru[z].kapasitas << ")\n";
                        ada = true;
                    }
                }
                z++;
            }
            if (!ada)
                cout << "Tidak ada ruang yang cocok.\n";
            tunggu();
        } else if (pilEdit == 4) {
            if (!pilihIdx("Kode ruangan", jmlruang) || !ru[idxEdit].aktif)
                continue;
            cout << "\nPeta " << ru[idxEdit].nama << " (.=kosong, #=terpakai)\nHari      S1  S2  S3  S4\n";
            h = 0;
            while (h < HARI) {
                cout << left << setw(10) << namaHari(h + 1);
                s = 0;
                while (s < SESI) {
                    if (ru[idxEdit].status[h][s] == 1) cout << "#   ";
                    else cout << ".   ";
                    s++;
                }
                cout << "\n";
                h++;
            }
            tunggu();
        } else if (pilEdit != 5) {
            cout << "Pilihan tidak valid!\n";
        }
    } while (pilEdit != 5);
}
// PROGRAM UTAMA
int main() {
    do {
        cout << "\n=== RUANGKELAS NICO ===\n"
             << "1.Tambah Ruang  2.Tampil Ruang  3.Edit Ruang  4.Hapus Ruang\n"
             << "5.Input Pesan   6.Tampil Pesan  7.Edit Pesan  8.Hapus Pesan\n"
             << "9.Inovasi & Analisis            0.Keluar\nPilih: ";
        cin >> pilihan;
        cin.ignore();
        switch (pilihan) {
            case 1: tambahDataRuangan(); break;
            case 2: tampilDataRuangan(); break;
            case 3: editDataRuangan(); break;
            case 4: hapusDataRuangan(); break;
            case 5: inputPemesanan(); break;
            case 6: tampilPemesanan(); break;
            case 7: editPemesanan(); break;
            case 8: hapusPemesanan(); break;
            case 9: menuInovasi(); break;
            case 0: return 0;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);
    return 0;
}
