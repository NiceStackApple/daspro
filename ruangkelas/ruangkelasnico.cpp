// ===================== JUDUL =====================
// Sistem Penjadwalan Ruangan (RUANGKELAS)
// Author : Nico Tsaqif Ramadhanu Al Habib

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ===================== KAMUS =====================
const int HARI = 6, SESI = 4, MAXFAS = 15, MAXRUANG = 100;
const int MAXJADWAL = MAXRUANG * HARI * SESI;

struct Ruangan {
    string nama;
    int kode, kapasitas;
    string fasilitas[MAXFAS];
    int jumlahTiapFasilitas[MAXFAS];
    int jumlahFasilitas;
    int status[HARI][SESI]; // 0 = kosong, 1 = terpakai
    bool aktif;             // true = aktif, false = dihapus logis
};

struct Jadwal {
    int kodeRuang, hari, sesi, peserta;
};

// Semua variabel dikumpulkan di satu tempat (global otomatis 0 / false / "")
Ruangan ru[MAXRUANG];
Ruangan temp, terpadat;
Jadwal Jad[MAXJADWAL];

int x, y, z, i, j, k, h, s, p;
int jmlfas, jmlruang, jmljadwal, jmlAktif;
int nextKode = 1;
int pilihan, sub, pil, arah, kd, idx;
int idxMax, maxSlot, slot, totalSlot, totalTerpakai, pakai;
double persen, totalPersen, rataRata;
char lanjut, yakin, lihat;
bool ketemu, ada, tukar, ok;
string namaCari, fasCari, nm;

// ===================== DESKRIPSI =====================

// ----- FUNGSI (return nilai) -----
string namaHari(int noHari) {
    if (noHari == 1) return "Senin";
    if (noHari == 2) return "Selasa";
    if (noHari == 3) return "Rabu";
    if (noHari == 4) return "Kamis";
    if (noHari == 5) return "Jumat";
    if (noHari == 6) return "Sabtu";
    return "-";
}

int cariKode(int kdCari, bool hanyaAktif) {
    k = 0;
    while (k < jmlruang) {
        if (ru[k].kode == kdCari && (hanyaAktif == false || ru[k].aktif == true))
            return k;
        k++;
    }
    return -1;
}

int hitungAktif() {
    i = 0; jmlAktif = 0;
    while (i < jmlruang) {
        if (ru[i].aktif == true) jmlAktif++;
        i++;
    }
    return jmlAktif;
}

int hitungTerpakai(Ruangan r) {
    h = 0; slot = 0;
    while (h < HARI) {
        s = 0;
        while (s < SESI) {
            if (r.status[h][s] == 1) slot++;
            s++;
        }
        h++;
    }
    return slot;
}

double hitungPersen(Ruangan r) {
    if (HARI * SESI == 0) return 0;
    return (hitungTerpakai(r) * 100.0) / (HARI * SESI);
}

Ruangan ambilTerpadat() { // fungsi return 1 ADT
    i = 0; idxMax = -1; maxSlot = -1;
    while (i < jmlruang) {
        if (ru[i].aktif == true && hitungTerpakai(ru[i]) > maxSlot) {
            maxSlot = hitungTerpakai(ru[i]);
            idxMax = i;
        }
        i++;
    }
    return ru[idxMax];
}

// ----- PROSEDUR MENU 1 - 9 -----
void InputData() {
    cout << "\n==== Input Data Ruangan ====\n";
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
            cout << "Kapasitas ruangan = ";
            cin >> ru[x].kapasitas;
        } while (ru[x].kapasitas <= 0);

        ru[x].kode = nextKode;
        nextKode++;
        ru[x].aktif = true;
        cout << "Kode ruangan = " << ru[x].kode << "\n";

        do {
            cout << "Jumlah fasilitas (0-" << MAXFAS << ") = ";
            cin >> jmlfas;
        } while (jmlfas < 0 || jmlfas > MAXFAS);
        cin.ignore();

        ru[x].jumlahFasilitas = jmlfas;
        y = 0;
        while (y < jmlfas) {
            do {
                cout << "Fasilitas ke-" << (y + 1) << " = ";
                getline(cin, ru[x].fasilitas[y]);
            } while (ru[x].fasilitas[y] == "" || ru[x].fasilitas[y] == " ");
            do {
                cout << "Jumlahnya = ";
                cin >> ru[x].jumlahTiapFasilitas[y];
                cin.ignore();
            } while (ru[x].jumlahTiapFasilitas[y] <= 0);
            y++;
        }
        x++;
        jmlruang = x;
        cout << "Lanjut tambah ruangan? (Y/T): ";
        cin >> lanjut;
        cin.ignore();
    } while (lanjut == 'Y' || lanjut == 'y');
}

void TampilRuang() {
    if (hitungAktif() == 0) { cout << "\nBelum ada data ruangan aktif!\n"; return; }
    cout << "\n========================================================\n"
         << "                    DATA " << jmlAktif << " RUANGAN\n"
         << "========================================================\n"
         << left << setw(6) << "Kode" << setw(16) << "Nama"
         << setw(13) << "Kapasitas" << setw(16) << "Fasilitas"
         << setw(4) << "Jml" << "\n"
         << "--------------------------------------------------------\n";
    z = 0;
    while (z < jmlruang) {
        if (ru[z].aktif == true) {
            cout << left << setw(6) << ru[z].kode
                 << setw(16) << ru[z].nama
                 << setw(13) << ru[z].kapasitas;
            y = 0;
            while (y < ru[z].jumlahFasilitas) {
                if (y > 0) cout << setw(35) << "";
                cout << setw(16) << ru[z].fasilitas[y]
                     << setw(4) << ru[z].jumlahTiapFasilitas[y] << "\n";
                y++;
            }
            if (ru[z].jumlahFasilitas == 0)
                cout << setw(16) << "-" << setw(4) << "-" << "\n";
        }
        z++;
    }
}

void CariRuang() {
    if (hitungAktif() == 0) { cout << "\nBelum ada data ruangan!\n"; return; }
    cout << "\n1. Cari Kode | 2. Cari Nama = "; cin >> sub; cin.ignore();
    if (sub == 1) {
        cout << "Kode ruangan = "; cin >> kd; cin.ignore();
        idx = cariKode(kd, true);
        if (idx == -1) cout << "Ruangan tidak ditemukan!\n";
        else cout << "Ketemu: " << ru[idx].kode << " | " << ru[idx].nama << " | Kap: " << ru[idx].kapasitas << "\n";
    } else if (sub == 2) {
        ketemu = false;
        cout << "Nama ruangan = "; getline(cin, namaCari);
        z = 0;
        while (z < jmlruang) {
            if (ru[z].aktif == true && ru[z].nama == namaCari) {
                cout << "Ketemu: " << ru[z].kode << " | " << ru[z].nama << " | Kap: " << ru[z].kapasitas << "\n";
                ketemu = true;
            }
            z++;
        }
        if (ketemu == false) cout << "Ruangan tidak ditemukan!\n";
    } else cout << "Pilihan tidak valid!\n";
}

void UbahRuang() {
    if (hitungAktif() == 0) { cout << "\nBelum ada data ruangan!\n"; return; }
    TampilRuang();
    cout << "\nKode yang diubah = "; cin >> kd; cin.ignore();
    idx = cariKode(kd, true);
    if (idx == -1) { cout << "Kode tidak ditemukan!\n"; return; }
    cout << "1. Nama | 2. Kapasitas | 3. Fasilitas = "; cin >> pil; cin.ignore();
    switch (pil) {
        case 1:
            do { cout << "Nama baru = "; getline(cin, ru[idx].nama); } while (ru[idx].nama == "" || ru[idx].nama == " ");
            break;
        case 2:
            do { cout << "Kapasitas baru = "; cin >> ru[idx].kapasitas; cin.ignore(); } while (ru[idx].kapasitas <= 0);
            break;
        case 3:
            do { cout << "Jumlah fasilitas baru (0-" << MAXFAS << ") = "; cin >> jmlfas; } while (jmlfas < 0 || jmlfas > MAXFAS);
            cin.ignore();
            ru[idx].jumlahFasilitas = jmlfas; y = 0;
            while (y < jmlfas) {
                do { cout << "Fasilitas ke-" << (y + 1) << " = "; getline(cin, ru[idx].fasilitas[y]); } while (ru[idx].fasilitas[y] == "" || ru[idx].fasilitas[y] == " ");
                do { cout << "Jumlahnya = "; cin >> ru[idx].jumlahTiapFasilitas[y]; cin.ignore(); } while (ru[idx].jumlahTiapFasilitas[y] <= 0);
                y++;
            }
            break;
        default: cout << "Pilihan tidak valid!\n";
    }
}

void HapusRuang() {
    if (jmlruang == 0) { cout << "\nBelum ada data ruangan!\n"; return; }
    cout << "\n1. Hapus (nonaktifkan) | 2. Aktifkan ulang = "; cin >> sub; cin.ignore();
    if (sub == 1) {
        if (hitungAktif() == 0) { cout << "Tidak ada ruangan aktif!\n"; return; }
        TampilRuang();
        cout << "\nKode yang dihapus = "; cin >> kd; cin.ignore();
        idx = cariKode(kd, true);
        if (idx == -1) { cout << "Kode tidak ditemukan!\n"; return; }
        cout << "Yakin hapus " << ru[idx].nama << "? (Y/T): "; cin >> yakin; cin.ignore();
        if (yakin == 'Y' || yakin == 'y') { ru[idx].aktif = false; cout << "Ruangan dinonaktifkan.\n"; }
    } else if (sub == 2) {
        ada = false; z = 0;
        while (z < jmlruang) {
            if (ru[z].aktif == false) { cout << "Kode: " << ru[z].kode << " | Nama: " << ru[z].nama << "\n"; ada = true; }
            z++;
        }
        if (ada == false) { cout << "Tidak ada ruangan yang dihapus.\n"; return; }
        cout << "Kode yang diaktifkan ulang = "; cin >> kd; cin.ignore();
        idx = cariKode(kd, false);
        if (idx == -1 || ru[idx].aktif == true) cout << "Kode tidak valid!\n";
        else { ru[idx].aktif = true; cout << "Ruangan " << ru[idx].nama << " aktif kembali!\n"; }
    } else cout << "Pilihan tidak valid!\n";
}

void UrutkanRuang() {
    if (hitungAktif() < 2) { cout << "\nMinimal 2 ruangan aktif!\n"; return; }
    cout << "\n1. Ascending (kecil-besar) | 2. Descending (besar-kecil) = "; cin >> arah; cin.ignore();
    if (arah != 1 && arah != 2) { cout << "Pilihan tidak valid!\n"; return; }
    i = 0;
    while (i < jmlruang - 1) {
        j = 0;
        while (j < jmlruang - 1 - i) {
            tukar = false;
            if (arah == 1 && ru[j].kapasitas > ru[j + 1].kapasitas) tukar = true;
            if (arah == 2 && ru[j].kapasitas < ru[j + 1].kapasitas) tukar = true;
            if (tukar) { temp = ru[j]; ru[j] = ru[j + 1]; ru[j + 1] = temp; }
            j++;
        }
        i++;
    }
    TampilRuang();
}

void PesanRuang() {
    if (hitungAktif() == 0) { cout << "\nBelum ada ruangan aktif!\n"; return; }
    cout << "\n1. Pesan Ruang | 2. Riwayat | 3. Cari Ruang Kosong = "; cin >> sub; cin.ignore();
    if (sub == 1) {
        if (jmljadwal >= MAXJADWAL) { cout << "Jadwal penuh!\n"; return; }
        TampilRuang();
        cout << "\nKode ruang = "; cin >> kd; cin.ignore();
        idx = cariKode(kd, true);
        if (idx == -1) { cout << "Kode tidak ditemukan!\n"; return; }
        do { cout << "Hari (1=Senin..6=Sabtu) = "; cin >> h; cin.ignore(); } while (h < 1 || h > HARI);
        do { cout << "Sesi (1-4) = "; cin >> s; cin.ignore(); } while (s < 1 || s > SESI);
        do { cout << "Jumlah peserta = "; cin >> p; cin.ignore(); } while (p <= 0);
        if (ru[idx].status[h - 1][s - 1] == 1) cout << "DITOLAK: Jadwal bentrok!\n";
        else if (p > ru[idx].kapasitas) cout << "DITOLAK: Kapasitas kurang!\n";
        else {
            ru[idx].status[h - 1][s - 1] = 1;
            Jad[jmljadwal].kodeRuang = kd; Jad[jmljadwal].hari = h;
            Jad[jmljadwal].sesi = s; Jad[jmljadwal].peserta = p; jmljadwal++;
            cout << "BERHASIL: Ruangan dipesan!\n";
        }
    } else if (sub == 2) {
        if (jmljadwal == 0) { cout << "Belum ada pesanan.\n"; return; }
        z = 0;
        while (z < jmljadwal) {
            idx = cariKode(Jad[z].kodeRuang, true);
            nm = "(nonaktif)";
            if (idx != -1) nm = ru[idx].nama;
            cout << (z + 1) << ". Kode " << Jad[z].kodeRuang << " (" << nm << ") - "
                 << namaHari(Jad[z].hari) << " S" << Jad[z].sesi << " - " << Jad[z].peserta << " org\n";
            z++;
        }
    } else if (sub == 3) {
        do { cout << "Hari (1-6) = "; cin >> h; cin.ignore(); } while (h < 1 || h > HARI);
        do { cout << "Sesi (1-4) = "; cin >> s; cin.ignore(); } while (s < 1 || s > SESI);
        ada = false; z = 0;
        while (z < jmlruang) {
            if (ru[z].aktif == true && ru[z].status[h - 1][s - 1] == 0) {
                cout << "- Kode " << ru[z].kode << " | " << ru[z].nama << " (Kap: " << ru[z].kapasitas << ")\n";
                ada = true;
            }
            z++;
        }
        if (ada == false) cout << "Tidak ada ruang kosong.\n";
    } else cout << "Pilihan tidak valid!\n";
}

void AnalisisRuang() {
    if (hitungAktif() == 0) { cout << "\nBelum ada ruangan aktif!\n"; return; }
    totalSlot = HARI * SESI; totalTerpakai = 0; totalPersen = 0;
    cout << "\n==== ANALISIS PENGGUNAAN ====\n"
         << left << setw(6) << "Kode" << setw(16) << "Nama" << setw(12) << "Terpakai" << "Persen\n";
    z = 0;
    while (z < jmlruang) {
        if (ru[z].aktif == true) {
            pakai = hitungTerpakai(ru[z]);
            persen = hitungPersen(ru[z]);
            totalTerpakai += pakai;
            totalPersen += persen;
            cout << left << setw(6) << ru[z].kode << setw(16) << ru[z].nama
                 << pakai << "/" << setw(10) << totalSlot << fixed << setprecision(1) << persen << "%\n";
        }
        z++;
    }
    rataRata = totalPersen / jmlAktif;
    terpadat = ambilTerpadat();
    cout << "Total terpakai : " << totalTerpakai << "\n"
         << "Rata-rata      : " << fixed << setprecision(1) << rataRata << "%\n"
         << "Terpadat       : " << terpadat.nama << " (" << hitungPersen(terpadat) << "%)\n";

    cout << "Lihat map jadwal 2D (0/1)? (Y/T): "; cin >> lihat; cin.ignore();
    if (lihat == 'Y' || lihat == 'y') {
        cout << "Kode ruangan = "; cin >> kd; cin.ignore();
        idx = cariKode(kd, true);
        if (idx == -1) { cout << "Kode tidak ditemukan!\n"; return; }
        cout << "\nMap " << ru[idx].nama << " (0=kosong, 1=terpakai)\nHari      S1  S2  S3  S4\n";
        h = 0;
        while (h < HARI) {
            cout << left << setw(10) << namaHari(h + 1);
            s = 0;
            while (s < SESI) { cout << ru[idx].status[h][s] << "   "; s++; }
            cout << "\n"; h++;
        }
    }
}

void Inovasi() {
    if (hitungAktif() == 0) { cout << "\nBelum ada ruangan aktif!\n"; return; }
    cout << "\n1. Rekomendasi Ruang | 2. Peta Jadwal 2D (. / #) = "; cin >> sub; cin.ignore();
    if (sub == 1) {
        do { cout << "Hari (1-6) = "; cin >> h; cin.ignore(); } while (h < 1 || h > HARI);
        do { cout << "Sesi (1-4) = "; cin >> s; cin.ignore(); } while (s < 1 || s > SESI);
        do { cout << "Peserta = "; cin >> p; cin.ignore(); } while (p <= 0);
        cout << "Fasilitas wajib (Enter jika bebas) = "; getline(cin, fasCari);
        ada = false; z = 0;
        while (z < jmlruang) {
            if (ru[z].aktif == true && ru[z].status[h - 1][s - 1] == 0 && ru[z].kapasitas >= p) {
                ok = (fasCari == ""); y = 0;
                while (y < ru[z].jumlahFasilitas) {
                    if (ru[z].fasilitas[y] == fasCari) ok = true;
                    y++;
                }
                if (ok) {
                    cout << "- Kode " << ru[z].kode << " | " << ru[z].nama << " (Kap: " << ru[z].kapasitas << ")\n";
                    ada = true;
                }
            }
            z++;
        }
        if (ada == false) cout << "Tidak ada ruang yang cocok.\n";
    } else if (sub == 2) {
        TampilRuang();
        cout << "Kode ruangan = "; cin >> kd; cin.ignore();
        idx = cariKode(kd, true);
        if (idx == -1) { cout << "Kode tidak ditemukan!\n"; return; }
        cout << "\nPeta " << ru[idx].nama << " (.=kosong, #=terpakai)\nHari      S1  S2  S3  S4\n";
        h = 0;
        while (h < HARI) {
            cout << left << setw(10) << namaHari(h + 1);
            s = 0;
            while (s < SESI) {
                if (ru[idx].status[h][s] == 1) cout << "#   ";
                else cout << ".   ";
                s++;
            }
            cout << "\n"; h++;
        }
    } else cout << "Pilihan tidak valid!\n";
}

// ----- PROGRAM UTAMA -----
int main() {
    do {
        cout << "\n=== SELAMAT DATANG DI RUANGKELAS NICO ===\n"
             << "1. Input data ruangan\n2. Tampil data ruangan\n3. Cari ruangan\n"
             << "4. Ubah data ruangan\n5. Hapus / aktifkan ulang ruangan\n"
             << "6. Urutkan ruangan (kapasitas)\n7. Pesan / riwayat / ruang kosong\n"
             << "8. Analisis & map 0/1\n9. Inovasi (rekomendasi & peta ASCII)\n0. Keluar\n"
             << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();
        switch (pilihan) {
            case 1: InputData(); break;
            case 2: TampilRuang(); break;
            case 3: CariRuang(); break;
            case 4: UbahRuang(); break;
            case 5: HapusRuang(); break;
            case 6: UrutkanRuang(); break;
            case 7: PesanRuang(); break;
            case 8: AnalisisRuang(); break;
            case 9: Inovasi(); break;
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);
    return 0;
}
