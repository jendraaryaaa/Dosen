#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TRANSAKSI 1000
#define PANJANG_KETERANGAN 100
#define NAMA_FILE "transaksi.dat"

typedef struct {
    int id;
    int jenis;            
    double nominal;
    char keterangan[PANJANG_KETERANGAN];
} Transaksi;

Transaksi daftarTransaksi[MAX_TRANSAKSI];
int jumlahTransaksi = 0;
int idBerikutnya = 1;

void hapusNewline(char teks[]) {
    teks[strcspn(teks, "\n")] = '\0';
}

int bacaInteger(const char pesan[]) {
    char input[100];
    int nilai;
    char karakterTambahan;

    while (1) {
        printf("%s", pesan);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input tidak dapat dibaca. Coba lagi.\n");
            continue;
        }

        if (sscanf(input, " %d %c", &nilai, &karakterTambahan) == 1) {
            return nilai;
        }

        printf("Input harus berupa angka bulat!\n");
    }
}

double bacaNominal(const char pesan[]) {
    char input[100];
    double nilai;
    char karakterTambahan;

    while (1) {
        printf("%s", pesan);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Input tidak dapat dibaca. Coba lagi.\n");
            continue;
        }

        if (sscanf(input, " %lf %c", &nilai, &karakterTambahan) == 1 &&
            nilai > 0) {
            return nilai;
        }

        printf("Nominal harus berupa angka lebih dari 0!\n");
    }
}

void bacaKeterangan(char keterangan[]) {
    while (1) {
        printf("Masukkan keterangan transaksi: ");

        if (fgets(keterangan, PANJANG_KETERANGAN, stdin) == NULL) {
            keterangan[0] = '\0';
        } else {
            hapusNewline(keterangan);
        }

        if (strlen(keterangan) > 0) {
            return;
        }

        printf("Keterangan tidak boleh kosong!\n");
    }
}

double hitungSaldo(void) {
    double saldo = 0;
    int i;

    for (i = 0; i < jumlahTransaksi; i++) {
        if (daftarTransaksi[i].jenis == 1) {
            saldo += daftarTransaksi[i].nominal;
        } else {
            saldo -= daftarTransaksi[i].nominal;
        }
    }

    return saldo;
}

void simpanData(void) {
    FILE *file = fopen(NAMA_FILE, "wb");

    if (file == NULL) {
        printf("Gagal membuka file untuk menyimpan data!\n");
        return;
    }

    fwrite(&jumlahTransaksi, sizeof(int), 1, file);

    if (jumlahTransaksi > 0) {
        fwrite(daftarTransaksi, sizeof(Transaksi),
               jumlahTransaksi, file);
    }

    fclose(file);
}

void bacaData(void) {
    FILE *file = fopen(NAMA_FILE, "rb");
    int jumlahFile;
    int i;
    int idTerbesar = 0;

    if (file == NULL) {
        jumlahTransaksi = 0;
        idBerikutnya = 1;
        return;
    }

    if (fread(&jumlahFile, sizeof(int), 1, file) != 1 ||
        jumlahFile < 0 || jumlahFile > MAX_TRANSAKSI) {
        printf("Data file tidak valid. Memulai dengan data kosong.\n");
        jumlahTransaksi = 0;
        fclose(file);
        return;
    }

    if (jumlahFile > 0) {
        size_t terbaca = fread(daftarTransaksi, sizeof(Transaksi),
                               jumlahFile, file);

        if (terbaca != (size_t)jumlahFile) {
            printf("Data file tidak lengkap. Memulai dengan data kosong.\n");
            jumlahTransaksi = 0;
            fclose(file);
            return;
        }
    }

    jumlahTransaksi = jumlahFile;

    for (i = 0; i < jumlahTransaksi; i++) {
        if (daftarTransaksi[i].id > idTerbesar) {
            idTerbesar = daftarTransaksi[i].id;
        }
    }

    idBerikutnya = idTerbesar + 1;
    fclose(file);
}

int cariIndexById(int id) {
    int i;

    for (i = 0; i < jumlahTransaksi; i++) {
        if (daftarTransaksi[i].id == id) {
            return i;
        }
    }

    return -1;
}

void tambahTransaksi(int jenis) {
    Transaksi transaksiBaru;

    if (jumlahTransaksi >= MAX_TRANSAKSI) {
        printf("\nKapasitas transaksi sudah penuh!\n");
        return;
    }

    transaksiBaru.id = idBerikutnya;
    transaksiBaru.jenis = jenis;

    printf("\n====================================\n");
    if (jenis == 1) {
        printf("          INPUT PEMASUKAN\n");
    } else {
        printf("         INPUT PENGELUARAN\n");
    }
    printf("====================================\n");

    transaksiBaru.nominal = bacaNominal("Masukkan nominal (Rp): ");

    if (jenis == 2 && transaksiBaru.nominal > hitungSaldo()) {
        printf("\nTransaksi gagal! Saldo tidak mencukupi.\n");
        return;
    }

    bacaKeterangan(transaksiBaru.keterangan);

    daftarTransaksi[jumlahTransaksi] = transaksiBaru;
    jumlahTransaksi++;
    idBerikutnya++;

    simpanData();

    if (jenis == 1) {
        printf("\nPemasukan berhasil disimpan!\n");
    } else {
        printf("\nPengeluaran berhasil disimpan!\n");
    }

    printf("ID transaksi: %d\n", transaksiBaru.id);
    printf("Saldo saat ini: Rp %.2f\n", hitungSaldo());
}

void tampilkanSaldo(void) {
    printf("\n====================================\n");
    printf("             CEK SALDO\n");
    printf("====================================\n");
    printf("Total saldo : Rp %.2f\n", hitungSaldo());
}

void tampilkanRiwayat(void) {
    int i;

    printf("\n====================================\n");
    printf("          RIWAYAT TRANSAKSI\n");
    printf("====================================\n");

    if (jumlahTransaksi == 0) {
        printf("Belum ada transaksi.\n");
        return;
    }

    printf("%-5s %-15s %-18s %s\n",
           "ID", "Jenis", "Nominal", "Keterangan");
    printf("---------------------------------------------------------------\n");

    for (i = 0; i < jumlahTransaksi; i++) {
        printf("%-5d %-15s Rp %-15.2f %s\n",
               daftarTransaksi[i].id,
               daftarTransaksi[i].jenis == 1 ? "Pemasukan" : "Pengeluaran",
               daftarTransaksi[i].nominal,
               daftarTransaksi[i].keterangan);
    }

    printf("---------------------------------------------------------------\n");
    printf("Saldo saat ini: Rp %.2f\n", hitungSaldo());
}

/* UPDATE: mengubah data transaksi berdasarkan ID */
void editTransaksi(void) {
    int id, index, jenisBaru;
    double nominalLama, nominalBaru;
    int jenisLama;
    char keteranganBaru[PANJANG_KETERANGAN];

    if (jumlahTransaksi == 0) {
        printf("\nBelum ada transaksi yang dapat diedit.\n");
        return;
    }

    tampilkanRiwayat();
    id = bacaInteger("\nMasukkan ID transaksi yang ingin diedit: ");
    index = cariIndexById(id);

    if (index == -1) {
        printf("\nTransaksi dengan ID tersebut tidak ditemukan.\n");
        return;
    }

    printf("\nData transaksi yang dipilih:\n");
    printf("ID         : %d\n", daftarTransaksi[index].id);
    printf("Jenis      : %s\n",
           daftarTransaksi[index].jenis == 1 ? "Pemasukan" : "Pengeluaran");
    printf("Nominal    : Rp %.2f\n", daftarTransaksi[index].nominal);
    printf("Keterangan : %s\n", daftarTransaksi[index].keterangan);

    printf("\nMasukkan data baru:\n");
    do {
        jenisBaru = bacaInteger("Jenis (1=Pemasukan, 2=Pengeluaran): ");
        if (jenisBaru != 1 && jenisBaru != 2) {
            printf("Jenis hanya boleh 1 atau 2.\n");
        }
    } while (jenisBaru != 1 && jenisBaru != 2);

    nominalBaru = bacaNominal("Nominal baru (Rp): ");
    bacaKeterangan(keteranganBaru);

    /* Periksa saldo setelah transaksi lama diganti dengan data baru. */
    nominalLama = daftarTransaksi[index].nominal;
    jenisLama = daftarTransaksi[index].jenis;

    daftarTransaksi[index].nominal = nominalBaru;
    daftarTransaksi[index].jenis = jenisBaru;
    strcpy(daftarTransaksi[index].keterangan, keteranganBaru);

    if (hitungSaldo() < 0) {
        daftarTransaksi[index].nominal = nominalLama;
        daftarTransaksi[index].jenis = jenisLama;
        printf("\nUpdate gagal! Perubahan membuat saldo menjadi negatif.\n");
        return;
    }

    simpanData();
    printf("\nTransaksi berhasil diperbarui!\n");
    printf("Saldo saat ini: Rp %.2f\n", hitungSaldo());
}

/* DELETE: menghapus transaksi berdasarkan ID */
void hapusTransaksi(void) {
    int id, index, i;
    int konfirmasi;

    if (jumlahTransaksi == 0) {
        printf("\nBelum ada transaksi yang dapat dihapus.\n");
        return;
    }

    tampilkanRiwayat();
    id = bacaInteger("\nMasukkan ID transaksi yang ingin dihapus: ");
    index = cariIndexById(id);

    if (index == -1) {
        printf("\nTransaksi dengan ID tersebut tidak ditemukan.\n");
        return;
    }

    printf("\nTransaksi yang akan dihapus:\n");
    printf("ID         : %d\n", daftarTransaksi[index].id);
    printf("Jenis      : %s\n",
           daftarTransaksi[index].jenis == 1 ? "Pemasukan" : "Pengeluaran");
    printf("Nominal    : Rp %.2f\n", daftarTransaksi[index].nominal);
    printf("Keterangan : %s\n", daftarTransaksi[index].keterangan);

    konfirmasi = bacaInteger("\nYakin ingin menghapus? (1=Ya, 0=Tidak): ");

    if (konfirmasi != 1) {
        printf("\nPenghapusan dibatalkan.\n");
        return;
    }

    for (i = index; i < jumlahTransaksi - 1; i++) {
        daftarTransaksi[i] = daftarTransaksi[i + 1];
    }

    jumlahTransaksi--;
    simpanData();

    printf("\nTransaksi berhasil dihapus!\n");
    printf("Saldo saat ini: Rp %.2f\n", hitungSaldo());
}

/* SORTING: Bubble Sort berdasarkan nominal terkecil */
void urutkanTransaksi(void) {
    int i, j;
    Transaksi sementara;

    if (jumlahTransaksi == 0) {
        printf("\nBelum ada transaksi untuk diurutkan.\n");
        return;
    }

    for (i = 0; i < jumlahTransaksi - 1; i++) {
        for (j = 0; j < jumlahTransaksi - i - 1; j++) {
            if (daftarTransaksi[j].nominal >
                daftarTransaksi[j + 1].nominal) {
                sementara = daftarTransaksi[j];
                daftarTransaksi[j] = daftarTransaksi[j + 1];
                daftarTransaksi[j + 1] = sementara;
            }
        }
    }

    simpanData();

    printf("\nTransaksi berhasil diurutkan dari nominal terkecil.\n");
    tampilkanRiwayat();
}

int mengandungTeks(const char teks[], const char kataKunci[]) {
    int i, j;

    if (kataKunci[0] == '\0') {
        return 1;
    }

    for (i = 0; teks[i] != '\0'; i++) {
        j = 0;

        while (kataKunci[j] != '\0' &&
               teks[i + j] != '\0' &&
               tolower((unsigned char)teks[i + j]) ==
               tolower((unsigned char)kataKunci[j])) {
            j++;
        }

        if (kataKunci[j] == '\0') {
            return 1;
        }
    }

    return 0;
}

/* SEARCHING: mencari transaksi berdasarkan keterangan */
void cariTransaksi(void) {
    char kataKunci[PANJANG_KETERANGAN];
    int i;
    int ditemukan = 0;

    if (jumlahTransaksi == 0) {
        printf("\nBelum ada transaksi untuk dicari.\n");
        return;
    }

    printf("\n====================================\n");
    printf("            CARI TRANSAKSI\n");
    printf("====================================\n");
    printf("Masukkan keterangan yang dicari: ");

    if (fgets(kataKunci, sizeof(kataKunci), stdin) == NULL) {
        return;
    }
    hapusNewline(kataKunci);

    printf("\nHasil pencarian:\n");
    printf("%-5s %-15s %-18s %s\n",
           "ID", "Jenis", "Nominal", "Keterangan");
    printf("---------------------------------------------------------------\n");

    for (i = 0; i < jumlahTransaksi; i++) {
        if (mengandungTeks(daftarTransaksi[i].keterangan, kataKunci)) {
            printf("%-5d %-15s Rp %-15.2f %s\n",
                   daftarTransaksi[i].id,
                   daftarTransaksi[i].jenis == 1 ?
                   "Pemasukan" : "Pengeluaran",
                   daftarTransaksi[i].nominal,
                   daftarTransaksi[i].keterangan);
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("Transaksi dengan keterangan tersebut tidak ditemukan.\n");
    } else {
        printf("Jumlah transaksi ditemukan: %d\n", ditemukan);
    }
}

void tampilkanMenu(void) {
    printf("\n============================================\n");
    printf("       APLIKASI PENGELOLAAN KEUANGAN\n");
    printf("============================================\n");
    printf("1. Pemasukan (Create)\n");
    printf("2. Pengeluaran (Create)\n");
    printf("3. Cek Saldo (Read)\n");
    printf("4. Riwayat Transaksi (Read)\n");
    printf("5. Keluar\n");
    printf("6. Urutkan Transaksi (Sorting)\n");
    printf("7. Cari Transaksi (Searching)\n");
    printf("8. Edit Transaksi (Update)\n");
    printf("9. Hapus Transaksi (Delete)\n");
    printf("============================================\n");
}

int main(void) {
    int pilihan;

    bacaData();

    printf("Data transaksi berhasil dimuat.\n");
    printf("Jumlah transaksi tersimpan: %d\n", jumlahTransaksi);

    do {
        tampilkanMenu();
        pilihan = bacaInteger("Masukkan pilihan menu: ");

        switch (pilihan) {
            case 1:
                tambahTransaksi(1);
                break;

            case 2:
                tambahTransaksi(2);
                break;

            case 3:
                tampilkanSaldo();
                break;

            case 4:
                tampilkanRiwayat();
                break;

            case 5:
                simpanData();
                printf("\nTerima kasih telah menggunakan aplikasi!\n");
                printf("Data transaksi berhasil disimpan.\n");
                printf("Program selesai.\n");
                break;

            case 6:
                urutkanTransaksi();
                break;

            case 7:
                cariTransaksi();
                break;

            case 8:
                editTransaksi();
                break;

            case 9:
                hapusTransaksi();
                break;

            default:
                printf("\nPilihan tidak tersedia. Silakan pilih 1-9.\n");
        }

    } while (pilihan != 5);

    return 0;
}
