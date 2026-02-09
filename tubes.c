#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STR_BUF 256
#define ADMIN_NAME "admin"
#define ADMIN_PASS "admin123"

#define DATA_AKUN "akun.bin"
#define DATA_AKUN_TEMP "akun.bin.temp"
#define DATA_LAPORAN "laporan.bin"
#define DATA_PENJUALAN "penjualan.bin"
#define DATA_KEUANGAN "keuangan.bin"
#define DATA_PANGAN "pangan.bin"

/* ===  Structs === */
#define ADMIN 0
#define MANDOR 1

#define JANUARI 1
#define FEBRUARI 2
#define MARET 3
#define APRIL 4
#define MEI 5
#define JUNI 6
#define JULI 7
#define AGUSTUS 8
#define SEPTEMBER 9
#define OKTOBER 10
#define NOVEMBER 11
#define DESEMBER 12

typedef struct {
  char username[STR_BUF];
  char password[STR_BUF];
  unsigned int role;
} Akun;

typedef struct {
  char nama[STR_BUF];
} Pangan;

typedef struct {
  Pangan pangan;
  unsigned int bulan;
  unsigned int tahun;
  unsigned int hasil_panen;
} Laporan;

typedef struct {
  unsigned int bulan;
  unsigned int tahun;
  int pemasukan;
  int pengeluaran_tetap;
  int pengeluaran_taktetap;
  int profit;
} Keuangan;

typedef struct {
  Pangan pangan;
  unsigned int bulan;
  unsigned int tahun;
  unsigned int berat;
  unsigned int harga_jual;
  char nama_pembeli[STR_BUF];
} Penjualan;

/* === Global Variables === */
Akun akun_logged;

/* === Prototype Functions === */
void menu_main();
void menu_login(const unsigned int role);

void menu_admin();

void menu_admin_pangan();
void menu_admin_pangan_all();
void menu_admin_pangan_cari();
void menu_admin_pangan_input();

void menu_admin_keuangan();
void menu_admin_keuangan_all();
void menu_admin_keuangan_cari();
void menu_admin_keuangan_input();

void menu_admin_laporan();
void menu_admin_laporan_keuangan();
void menu_admin_laporan_panen();
void menu_admin_laporan_pangan();
void menu_admin_laporan_penjualan();
void menu_admin_laporan_penjualan_all();
void menu_admin_laporan_penjualan_pangan();

void menu_admin_akun();
void menu_admin_akun_tambah();
void menu_admin_akun_hapus();
void menu_admin_akun_password();
void menu_admin_akun_lihat();

void menu_mandor();
void menu_mandor_pangan();
void menu_mandor_panen();
void menu_mandor_penjualan();
void menu_mandor_rekapan();

void sortir_panen(const char *filter, Laporan arr[], const int n,
                  bool ascending);
void sortir_penjualan(const char *filter, Penjualan arr[], const int n,
                      bool ascending);
int cari_panen(const char *nama, Laporan arr[], const int n);

/* === Helper Functions === */
void printf_clear() {
#ifdef _WIN32
  system("cls");
#else
  printf("\e[1;1H\e[2J");
#endif
}

void input_enter() {
  printf("Tekan enter untuk melanjutkan!");
  while (getchar() != '\n') {
  }
}

void input_clean() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

void input_string(char str[]) {
  fgets(str, STR_BUF, stdin);
  str[strlen(str) - 1] = '\0';
}

bool input_int(int *num) {
  bool status = false;
  status = scanf("%d", num);
  input_clean();
  return status;
}

bool input_int_werror(int *num, char err_str[]) {
  bool status = false;
  status = scanf("%d", num);
  input_clean();

  if (!status) {
    printf("%s", err_str);
    input_enter();
  }

  return status;
}

bool input_float(float *num) {
  bool status = false;
  status = scanf("%f", num);
  input_clean();
  return status;
}

bool input_float_werror(float *num, char err_str[]) {
  bool status = false;
  status = scanf("%f", num);
  input_clean();

  if (!status) {
    printf("%s", err_str);
    input_enter();
  }

  return status;
}

/* === Actual Functions === */
int main() {
  menu_main();
  return 0;
}

void menu_main() {
  int pilihan;

  while (true) {
    printf_clear();

    printf("+----------- === D'Tani === ---------+\n");
    printf("| Selamat datang di D'Tani, aplikasi |\n");
    printf("| manajemen pertanian!               |\n");
    printf("+------------------------------------+\n");
    printf("| 1. Login sebagai Admin             |\n");
    printf("| 2. Login sebagai Mandor            |\n");
    printf("| 0. Keluar                          |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_login(ADMIN);
      break;
    case 2:
      menu_login(MANDOR);
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_login(const unsigned int role) {
  Akun akun;
  FILE *fp_user;
  char username[STR_BUF];
  char password[STR_BUF];

  int try = 3;
  bool found = false;
  bool not_here = false;

  while (try != 0) {
    try--;
    printf_clear();

    printf("+-------- === Login Akun === --------+\n");
    printf("-> Username: ");
    input_string(username);

    printf("-> Password: ");
    input_string(password);

    found = false;
    not_here = false;

    // Default admin user check
    if (role == ADMIN && (strcmp(ADMIN_NAME, username) == 0) &&
        (strcmp(ADMIN_PASS, password) == 0)) {
      found = true;
      strncpy(akun_logged.username, "Default Admin", STR_BUF);
      strncpy(akun_logged.password, ADMIN_PASS, STR_BUF);
      akun_logged.role = ADMIN;
      break;
    }

    fp_user = fopen(DATA_AKUN, "rb");
    if (fp_user) {
      while (fread(&akun, sizeof(akun), 1, fp_user)) {
        // Username checking
        if (strcmp(akun.username, username) == 0 ||
            strcmp(akun.username, ADMIN_NAME) == 0) {
          found = true;

          // Role checking
          if (akun.role == role) {
            // Password checking
            if (strcmp(akun.password, password) == 0) {
              akun_logged = akun;
            }
          } else {
            not_here = true;
          }
          break;
        }
      }
      fclose(fp_user);
    }

    if (found)
      break;

    if (not_here) {
      if (role == ADMIN || strcmp(akun.username, ADMIN_NAME) == 0)
        printf("Silahkan login ke Admin!\n");
      else
        printf("Silahkan login ke Mandor!\n");

      input_enter();
      break;
    } else {
      printf("Username atau Password salah! Sisa percobaan: %d\n", try);
      input_enter();
    }
  }

  if (found && !not_here) {
    if (akun_logged.role == ADMIN)
      menu_admin();
    else
      menu_mandor();
  }

  memset(&akun_logged, 0, sizeof(akun_logged));
  return;
}

void menu_admin() {
  int pilihan;

  while (true) {
    printf_clear();

    printf("+----------- === Admin === ----------+\n");
    printf("| Selamat datang di menu Admin.      |\n");
    printf("| Silahkan pilih menu berikut!       |\n");
    printf("+------------------------------------+\n");
    printf("| 1. Manajemen Data Pangan           |\n");
    printf("| 2. Manajemen Keuangan              |\n");
    printf("| 3. Laporan Produksi                |\n");
    printf("| 4. Manajemen Akun                  |\n");
    printf("| 0. Keluar                          |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_admin_pangan();
      break;
    case 2:
      menu_admin_keuangan();
      break;
    case 3:
      menu_admin_laporan();
      break;
    case 4:
      menu_admin_akun();
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_admin_pangan() {
  int pilihan;

  while (true) {
    printf_clear();

    printf("+------ === Admin > Pangan === ------+\n");
    printf("| Selamat datang di menu pangan      |\n");
    printf("| Silahkan pilih menu berikut!       |\n");
    printf("+------------------------------------+\n");
    printf("| 1. Tampilkan semua pangan          |\n");
    printf("| 2. Cari nama pangan                |\n");
    printf("| 3. Tambah pangan                   |\n");
    printf("| 0. Keluar                          |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_admin_pangan_all();
      break;
    case 2:
      menu_admin_pangan_cari();
      break;
    case 3:
      menu_admin_pangan_input();
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_admin_pangan_all() {
  FILE *fp_data = NULL;
  Pangan pangan_data = {0};
  int idx = 1;

  printf_clear();
  printf("+-------- === List Pangan === ------+\n");

  // Check whether it is empty or exist
  fp_data = fopen(DATA_PANGAN, "rb");
  if (!fp_data) {
    printf("Belum ada pangan...\n");
    input_enter();
    return;
  }

  printf("No | %-20s \n", "Nama Pangan");
  while (fread(&pangan_data, sizeof(Pangan), 1, fp_data)) {
    printf("%2d | %-20s\n", idx++, pangan_data.nama);
  }

  fclose(fp_data);
  input_enter();
}

void menu_admin_pangan_cari() {
  FILE *fp_data = NULL;
  Pangan pangan_data = {0};
  Pangan pangan_cari = {0};
  bool found = false;

  printf_clear();
  printf("+-------- === Cari Pangan === ------+\n");

  fp_data = fopen(DATA_PANGAN, "rb");
  if (!fp_data) {
    printf("Belum ada pangan...\n");
    input_enter();
    return;
  }

  printf("-> Nama Pangan: ");
  input_string(pangan_cari.nama);

  while (fread(&pangan_data, sizeof(Pangan), 1, fp_data)) {
    if (strcmp(pangan_data.nama, pangan_cari.nama) == 0) {
      found = true;
      break;
    }
  }

  fclose(fp_data);

  if (!found)
    printf("Nama pangan tidak ditemukan!\n");
  else
    printf("Pangan ditemukan!\n");

  input_enter();
}

void menu_admin_pangan_input() {
  FILE *fp_new = NULL;
  Pangan pangan_data = {0};
  Pangan pangan_baru = {0};
  bool exist = false;

  printf_clear();
  printf("+------- === Tambah Pangan === ------+\n");
  printf("-> Nama pangan: ");
  input_string(pangan_baru.nama);

  // Check whether it is empty or exist
  fp_new = fopen(DATA_PANGAN, "rb+");
  if (!fp_new) {
    fp_new = fopen(DATA_PANGAN, "wb+");
  }

  while (fread(&pangan_data, sizeof(Pangan), 1, fp_new)) {
    if (strcmp(pangan_data.nama, pangan_baru.nama) == 0) {
      exist = true;
      break;
    }
  }

  if (exist) {
    printf("Pangan sudah ada!\n");
  } else {
    fseek(fp_new, 0, SEEK_END);
    fwrite(&pangan_baru, sizeof(Pangan), 1, fp_new);
    printf("Pangan berhasil ditambahkan!\n");
  }

  fclose(fp_new);
  input_enter();
}

void menu_admin_keuangan() {
  int pilihan;

  while (true) {
    printf_clear();

    printf("+----- === Admin > Keuangan === -----+\n");
    printf("| Selamat datang di menu keuangan    |\n");
    printf("| Silahkan pilih menu berikut!       |\n");
    printf("+------------------------------------+\n");
    printf("| 1. Lihat semua pemasukan           |\n");
    printf("| 2. Cari pemasukan                  |\n");
    printf("| 3. Input pengeluaran               |\n");
    printf("| 0. Kembali                         |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_admin_keuangan_all();
      break;
    case 2:
      menu_admin_keuangan_cari();
      break;
    case 3:
      menu_admin_keuangan_input();
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_admin_keuangan_all() { menu_admin_laporan_keuangan(); }

void menu_admin_keuangan_cari() {
  FILE *fp_data = NULL;
  Keuangan keuangan_data = {0};

  int bulan = 0;
  int tahun = 0;
  bool exist = false;

  printf_clear();
  printf("+----- === Cari Keuangan === ----+\n");
  printf("-> Bulan (1-12): ");
  if (!input_int_werror(&bulan, "Bulan tidak valid!\n"))
    return;

  if (bulan > 12 || bulan < 1) {
    printf("Bulan tidak valid!\n");
    input_enter();
    return;
  }

  printf("-> Tahun: ");
  if (!input_int_werror(&tahun, "Tahun tidak valid!\n"))
    return;

  fp_data = fopen(DATA_KEUANGAN, "rb");
  if (!fp_data) {
    printf("Belum ada data keuangan...\n");
    input_enter();
    return;
  }

  while (fread(&keuangan_data, sizeof(Keuangan), 1, fp_data)) {
    if (keuangan_data.bulan == bulan && keuangan_data.tahun == tahun) {
      exist = true;
      break;
    }
  }

  if (exist) {
    printf("=> Pemasukan              : %d\n", keuangan_data.pemasukan);
    printf("=> Pengeluaran tetap      : %d\n", keuangan_data.pengeluaran_tetap);
    printf("=> Pengeluaran tidak tetap: %d\n",
           keuangan_data.pengeluaran_taktetap);
    printf("=> Profit                 : %d\n", keuangan_data.profit);
  } else
    printf("Data keuangan tidak ada!\n");

  fclose(fp_data);
  input_enter();
}

void menu_admin_keuangan_input() {
  FILE *fp_new = NULL;
  FILE *fp_pemasukan = NULL;
  Keuangan keuangan_data = {0};
  Keuangan keuangan_baru = {0};
  Penjualan pemasukan = {0};

  bool exist = false;

  printf_clear();
  printf("+----- === Input Pengeluaran === ----+\n");
  printf("-> Bulan (1-12): ");
  if (!input_int_werror(&keuangan_baru.bulan, "Bulan tidak valid!\n"))
    return;

  if (keuangan_baru.bulan > 12 || keuangan_baru.bulan < 1) {
    printf("Bulan tidak valid!\n");
    input_enter();
    return;
  }

  printf("-> Tahun: ");
  if (!input_int_werror(&keuangan_baru.tahun, "Tahun tidak valid!\n"))
    return;

  fp_new = fopen(DATA_KEUANGAN, "rb+");
  if (!fp_new) {
    fp_new = fopen(DATA_KEUANGAN, "wb+");
  }

  fp_pemasukan = fopen(DATA_PENJUALAN, "rb+");
  if (!fp_pemasukan) {
    fp_pemasukan = fopen(DATA_PENJUALAN, "wb+");
  }

  while (fread(&keuangan_data, sizeof(Keuangan), 1, fp_new)) {
    if (keuangan_data.bulan == keuangan_baru.bulan &&
        keuangan_data.tahun == keuangan_baru.tahun) {
      exist = true;
      keuangan_baru = keuangan_data;
      break;
    }
  }

  rewind(fp_pemasukan);
  keuangan_baru.pemasukan = 0;

  while (fread(&pemasukan, sizeof(Penjualan), 1, fp_pemasukan)) {
    if (pemasukan.bulan == keuangan_baru.bulan &&
        pemasukan.tahun == keuangan_baru.tahun) {
      keuangan_baru.pemasukan += pemasukan.harga_jual;
    }
  }

  if (keuangan_baru.pemasukan != 0)
    printf("=> Total Pemasukan: %d\n", keuangan_baru.pemasukan);
  else {
    printf("=> Total Pemasukan: Belum ada\n");
    keuangan_baru.pemasukan = 0;
  }

  printf("-> Pengeluaran tetap: ");
  if (!input_int_werror(&keuangan_baru.pengeluaran_tetap,
                        "Angka tidak valid!\n")) {
    fclose(fp_new);
    fclose(fp_pemasukan);
    return;
  }
  printf("-> Pengeluaran tidak tetap: ");
  if (!input_int_werror(&keuangan_baru.pengeluaran_taktetap,
                        "Angka tidak valid!\n")) {
    fclose(fp_new);
    fclose(fp_pemasukan);
    return;
  }

  keuangan_baru.profit =
      keuangan_baru.pemasukan -
      (keuangan_baru.pengeluaran_tetap + keuangan_baru.pengeluaran_taktetap);

  if (exist) {
    fseek(fp_new, -sizeof(Keuangan), SEEK_CUR);
  } else {
    fseek(fp_new, 0, SEEK_END);
  }

  fwrite(&keuangan_baru, sizeof(Keuangan), 1, fp_new);

  printf("Data berhasil diupdate!\n");

  fclose(fp_new);
  fclose(fp_pemasukan);
  input_enter();
}

void menu_admin_laporan() {
  int pilihan;

  while (true) {
    printf_clear();

    printf("+------ === Admin > Laporan === -----+\n");
    printf("| Selamat datang di manajemen laporan|\n");
    printf("| Silahkan pilih menu berikut!       |\n");
    printf("+------------------------------------+\n");
    printf("| 1. Laporan Keuangan                |\n");
    printf("| 2. Laporan Panen                   |\n");
    printf("| 3. Laporan Pangan                  |\n");
    printf("| 4. Laporan Penjualan               |\n");
    printf("| 0. Kembali                         |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_admin_laporan_keuangan();
      break;
    case 2:
      menu_admin_laporan_panen();
      break;
    case 3:
      menu_admin_laporan_pangan();
      break;
    case 4:
      menu_admin_laporan_penjualan();
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_admin_laporan_keuangan() {
  FILE *fp_keuangan = NULL;
  Keuangan keuangan = {0};

  printf_clear();

  printf("+----- === Laporan Keuangan === -----+\n");

  fp_keuangan = fopen(DATA_KEUANGAN, "rb");
  if (!fp_keuangan) {
    printf("Belum ada laporan...\n");
    input_enter();
    return;
  }

  printf("Bulan/Tahun | Pemasukan | Pengeluaran | Profit\n");
  while (fread(&keuangan, sizeof(keuangan), 1, fp_keuangan)) {
    printf("   %02d/%-4d  | %-9d | %-11d | %-d\n", keuangan.bulan,
           keuangan.tahun, keuangan.pemasukan,
           keuangan.pengeluaran_tetap + keuangan.pengeluaran_taktetap,
           keuangan.profit);
  }
  fclose(fp_keuangan);
  input_enter();
}

void menu_admin_laporan_panen() {
  FILE *fp_data = NULL;
  Laporan *laporan_arr = NULL;
  Laporan laporan_data = {0};
  int idx = 0;

  int pilihan = 1;
  int last_pilihan = 1;
  bool is_ascending = true;

  printf("+------- === Laporan Panen === ------+\n");

  fp_data = fopen(DATA_LAPORAN, "rb");
  if (!fp_data) {
    printf("Laporan panen belum ada...\n");
    input_enter();
    return;
  }

  while (fread(&laporan_data, sizeof(Laporan), 1, fp_data)) {
    Laporan *temp = realloc(laporan_arr, (idx + 1) * sizeof(Laporan));
    if (!temp) {
      printf("Uh oh...!\n");
      free(laporan_arr);
      fclose(fp_data);
      return;
    }
    laporan_arr = temp;
    laporan_arr[idx] = laporan_data;
    idx++;
  }
  fclose(fp_data);

  if (idx == 0) {
    printf("Laporan panen belum ada...\n");
    input_enter();
    free(laporan_arr);
    return;
  }

  sortir_panen("nama", laporan_arr, idx, true);

  while (true) {
    printf_clear();

    char sort_indicator[10];
    strcpy(sort_indicator, is_ascending ? "(↑)" : "(↓)");

    printf("Sortir saat ini: [%s] %s\n", (last_pilihan == 1) ? "Nama" : "Berat",
           sort_indicator);

    printf("No | %-10s | Bulan/Tahun | Hasil Panen (Ton)\n", "Nama");

    for (int i = 0; i < idx; i++) {
      printf("%02d | %-10s |    %02d/%-4d  | %-17d\n", i + 1,
             laporan_arr[i].pangan.nama, laporan_arr[i].bulan,
             laporan_arr[i].tahun, laporan_arr[i].hasil_panen);
    }

    printf("\n[1]: Nama | [2]: Hasil Panen | [0]: Kembali\n");
    printf("Pilihan : ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    if (pilihan == 0) {
      free(laporan_arr);
      return;
    }

    if (pilihan == last_pilihan) {
      is_ascending = !is_ascending;
    } else {
      is_ascending = true;
      last_pilihan = pilihan;
    }

    switch (pilihan) {
    case 1:
      sortir_panen("nama", laporan_arr, idx, is_ascending);
      break;
    case 2:
      sortir_panen("berat", laporan_arr, idx, is_ascending);
      break;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_admin_laporan_pangan() {
  int pilihan;

  while (true) {
    printf_clear();
    printf("+------ === Laporan Pangan === ------+\n");
    printf("| 1. Tampilkan semua pangan          |\n");
    printf("| 2. Cari nama pangan                |\n");
    printf("| 0. Kembali                         |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_admin_pangan_all();
      break;
    case 2:
      menu_admin_pangan_cari();
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_admin_laporan_penjualan() {
  int pilihan;

  while (true) {
    printf_clear();
    printf("+---- === Laporan Penjualan === -----+\n");
    printf("| 1. Tampilkan semua penjualan       |\n");
    printf("| 2. Cari berdasarkan pangan         |\n");
    printf("| 0. Kembali                         |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_admin_laporan_penjualan_all();
      break;
    case 2:
      menu_admin_laporan_penjualan_pangan();
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_admin_laporan_penjualan_all() {
  FILE *fp_data = NULL;
  Penjualan *penjualan_arr = NULL;
  Penjualan penjualan_data = {0};
  int idx = 0;

  int pilihan = 1;
  int last_pilihan = 1;
  bool is_ascending = true;

  printf("+----- === Laporan Penjualan === ----+\n");

  fp_data = fopen(DATA_PENJUALAN, "rb");
  if (!fp_data) {
    printf("Laporan penjualan belum ada...\n");
    input_enter();
    return;
  }

  while (fread(&penjualan_data, sizeof(Penjualan), 1, fp_data)) {
    Penjualan *temp = realloc(penjualan_arr, (idx + 1) * sizeof(Penjualan));
    if (!temp) {
      printf("Uh Oh...\n");
      free(penjualan_arr);
      fclose(fp_data);
      return;
    }
    penjualan_arr = temp;
    penjualan_arr[idx] = penjualan_data;
    idx++;
  }
  fclose(fp_data);

  if (idx == 0) {
    printf("Laporan penjualan belum ada...\n");
    input_enter();
    free(penjualan_arr);
    return;
  }

  sortir_penjualan("nama", penjualan_arr, idx, true);

  while (true) {
    printf_clear();

    char sort_indicator[10];
    strcpy(sort_indicator, is_ascending ? "(↑)" : "(↓)");

    printf("Sortir saat ini: [%s] %s\n",
           (last_pilihan == 1)   ? "Nama"
           : (last_pilihan == 2) ? "Berat"
                                 : "Harga",
           sort_indicator);

    printf("No | %-10s | Bulan/Tahun | Berat (Ton) | Harga Jual | Pembeli\n",
           "Nama");

    for (int i = 0; i < idx; i++) {
      printf("%02d | %-10s |    %02d/%-4d  | %-11d | %-10d | %-s\n", i + 1,
             penjualan_arr[i].pangan.nama, penjualan_arr[i].bulan,
             penjualan_arr[i].tahun, penjualan_arr[i].berat,
             penjualan_arr[i].harga_jual, penjualan_arr[i].nama_pembeli);
    }

    printf("\n[1]: Nama | [2]: Berat | [3]: Harga | [0]: Kembali\n");
    printf("Pilihan : ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    if (pilihan == 0) {
      free(penjualan_arr);
      return;
    }

    if (pilihan == last_pilihan) {
      is_ascending = !is_ascending;
    } else {
      is_ascending = true;
      last_pilihan = pilihan;
    }

    switch (pilihan) {
    case 1:
      sortir_penjualan("nama", penjualan_arr, idx, is_ascending);
      break;
    case 2:
      sortir_penjualan("berat", penjualan_arr, idx, is_ascending);
      break;
    case 3:
      sortir_penjualan("harga", penjualan_arr, idx, is_ascending);
      break;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_admin_laporan_penjualan_pangan() {
  FILE *fp_data = NULL;
  Penjualan penjualan = {0};
  char nama[STR_BUF];
  bool found = false;

  printf_clear();
  printf("+-- === Cari Penjualan Berdasarkan Pangan === --+\n");
  printf("-> Nama Pangan: ");
  input_string(nama);

  fp_data = fopen(DATA_PENJUALAN, "rb");
  if (!fp_data) {
    printf("Belum ada data penjualan...\n");
    input_enter();
    return;
  }

  printf("\nNama | Bulan/Tahun | Berat |  Harga   | Pembeli\n");

  while (fread(&penjualan, sizeof(Penjualan), 1, fp_data)) {
    if (strcmp(penjualan.pangan.nama, nama) == 0) {
      found = true;
      printf("%s |    %02d/%-4d  | %-5d | %-5d | %s\n", penjualan.pangan.nama,
             penjualan.bulan, penjualan.tahun, penjualan.berat,
             penjualan.harga_jual, penjualan.nama_pembeli);
    }
  }

  fclose(fp_data);

  if (!found)
    printf("Data penjualan tidak ditemukan!\n");

  input_enter();
}

void menu_admin_akun() {
  int pilihan;

  while (true) {
    printf_clear();

    printf("+------- === Admin > Akun === -------+\n");
    printf("| Selamat datang di manajemen akun   |\n");
    printf("| Silahkan pilih menu berikut!       |\n");
    printf("+------------------------------------+\n");
    printf("| 1. Tambah Akun                     |\n");
    printf("| 2. Hapus Akun                      |\n");
    printf("| 3. Ganti Password                  |\n");
    printf("| 4. Lihat Akun                      |\n");
    printf("| 0. Kembali                         |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_admin_akun_tambah();
      break;
    case 2:
      menu_admin_akun_hapus();
      break;
    case 3:
      menu_admin_akun_password();
      break;
    case 4:
      menu_admin_akun_lihat();
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_admin_akun_tambah() {
  FILE *fp_new = NULL;
  Akun akun_data = {0};
  Akun akun_baru = {0};
  char input_role[STR_BUF];
  bool exist = false;

  printf_clear();
  printf("+-------- === Tambah Akun === -------+\n");
  printf("-> Username: ");
  input_string(akun_baru.username);

  printf("-> Password: ");
  input_string(akun_baru.password);

  printf("-> Role (Admin | Mandor): ");
  input_string(input_role);

  // Check whether it is empty or exist
  fp_new = fopen(DATA_AKUN, "rb+");
  if (!fp_new) {
    fp_new = fopen(DATA_AKUN, "wb+");
  }

  while (fread(&akun_data, sizeof(Akun), 1, fp_new)) {
    if (strcmp(akun_data.username, akun_baru.username) == 0) {
      exist = true;
      break;
    }
  }

  if (exist) {
    printf("Akun sudah ada!\n");
  } else {
    if (strcmp("Admin", input_role) == 0 || strcmp("admin", input_role) == 0)
      akun_baru.role = ADMIN;
    else if (strcmp("Mandor", input_role) == 0 ||
             strcmp("mandor", input_role) == 0)
      akun_baru.role = MANDOR;
    else {
      printf("Role tidak valid! Menggunakan akun mandor...\n");
      akun_baru.role = MANDOR;
    }

    fseek(fp_new, 0, SEEK_END);
    fwrite(&akun_baru, sizeof(Akun), 1, fp_new);
    printf("Akun berhasil dibuat!\n");
  }
  fclose(fp_new);

  input_enter();
}

void menu_admin_akun_hapus() {
  FILE *fp_new = NULL;
  FILE *fp_old = NULL;
  Akun akun_lama = {0};
  char username_target[STR_BUF];

  printf_clear();
  printf("+--------- === Hapus Akun === -------+\n");

  // Check whether it is empty
  fp_old = fopen(DATA_AKUN, "rb");
  if (!fp_old) {
    printf("Belum ada akun...\n");
    input_enter();
    return;
  }

  printf("-> Username: ");
  input_string(username_target);

  fp_new = fopen(DATA_AKUN_TEMP, "wb");

  while (fread(&akun_lama, sizeof(Akun), 1, fp_old)) {
    if (strcmp(akun_lama.username, username_target) != 0) {
      fwrite(&akun_lama, sizeof(Akun), 1, fp_new);
    }
  }

  fclose(fp_old);
  fclose(fp_new);

  remove(DATA_AKUN);
  rename(DATA_AKUN_TEMP, DATA_AKUN);

  printf("Akun berhasil dihapus (jika ada)!\n");
  input_enter();
}

void menu_admin_akun_password() {
  FILE *fp_new = NULL;
  Akun akun_data = {0};
  Akun akun_baru = {0};
  bool exist = false;

  printf_clear();
  printf("+------ === Ganti Password === ------+\n");
  fp_new = fopen(DATA_AKUN, "rb+");
  if (!fp_new) {
    printf("Belum ada akun...\n");
    input_enter();
    return;
  }

  printf("-> Username: ");
  input_string(akun_baru.username);

  printf("-> Password Baru: ");
  input_string(akun_baru.password);

  while (fread(&akun_data, sizeof(Akun), 1, fp_new)) {
    if (strcmp(akun_data.username, akun_baru.username) == 0) {
      exist = true;
      akun_baru.role = akun_data.role;

      fseek(fp_new, -sizeof(Akun), SEEK_CUR);
      fwrite(&akun_baru, sizeof(Akun), 1, fp_new);
      break;
    }
  }

  if (!exist) {
    printf("Akun tidak ditemukan!\n");
  } else {
    printf("Password berhasil diganti!\n");
  }
  fclose(fp_new);
  input_enter();
}

void menu_admin_akun_lihat() {
  FILE *fp_data = NULL;
  Akun akun_data = {0};
  int idx = 1;

  printf_clear();
  printf("+-------- === List Akun === -------+\n");

  // Check whether it is empty or exist
  fp_data = fopen(DATA_AKUN, "rb");
  if (!fp_data) {
    printf("Belum ada akun...\n");
    input_enter();
    return;
  }

  printf("No | %-20s | %-20s | Role\n", "Nama", "Password");
  while (fread(&akun_data, sizeof(Akun), 1, fp_data)) {
    printf("%2d | %-20s | %-20s | %-s\n", idx++, akun_data.username,
           akun_data.password, akun_data.role ? "Mandor" : "Admin");
  }

  fclose(fp_data);

  input_enter();
}

void menu_mandor() {
  int pilihan;

  while (true) {
    printf_clear();

    printf("+----------- === Mandor === ---------+\n");
    printf("| Selamat datang di menu Mandor.     |\n");
    printf("| Silahkan pilih menu berikut!       |\n");
    printf("+------------------------------------+\n");
    printf("| 1. Lihat Data Pangan               |\n");
    printf("| 2. Input Hasil Panen               |\n");
    printf("| 3. Input Laporan Penjualan         |\n");
    printf("| 4. Rekapan Bulanan                 |\n");
    printf("| 0. Keluar                          |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_mandor_pangan();
      break;
    case 2:
      menu_mandor_panen();
      break;
    case 3:
      menu_mandor_penjualan();
      break;
    case 4:
      menu_mandor_rekapan();
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void menu_mandor_pangan() { menu_admin_laporan_pangan(); }

void menu_mandor_panen() {
  FILE *fp_new = NULL;
  Laporan laporan;

  fp_new = fopen(DATA_LAPORAN, "ab");
  if (!fp_new) {
    fp_new = fopen(DATA_LAPORAN, "wb");
  }

  printf_clear();
  printf("+---- === Input Hasil Panen === -----+\n");
  printf("-> Nama pangan: ");
  input_string(laporan.pangan.nama);
  printf("-> Bulan (1-12): ");
  if (!input_int_werror(&laporan.bulan, "Angka tidak valid!\n")) {
    fclose(fp_new);
    return;
  }
  if (laporan.bulan > 12 || laporan.bulan < 1) {
    printf("Angka tidak valid!\n");
    input_enter();
    fclose(fp_new);
    return;
  }
  printf("-> Tahun: ");
  if (!input_int_werror(&laporan.tahun, "Angka tidak valid!\n")) {
    fclose(fp_new);
    return;
  }
  printf("-> Hasil Panen (ton): ");
  if (!input_int_werror(&laporan.hasil_panen, "Angka tidak valid!\n")) {
    fclose(fp_new);
    return;
  }
  fseek(fp_new, 0, SEEK_END);
  fwrite(&laporan, sizeof(Laporan), 1, fp_new);
  fclose(fp_new);

  printf("Laporan berhasil dikirimkan!\n");
  input_enter();
  return;
}

void menu_mandor_penjualan() {
  FILE *fp_new = NULL;
  Penjualan penjualan;

  fp_new = fopen(DATA_PENJUALAN, "ab");
  if (!fp_new) {
    fp_new = fopen(DATA_PENJUALAN, "wb");
  }

  printf_clear();
  printf("+---- === Input Hasil Panen === -----+\n");
  printf("-> Nama pangan: ");
  input_string(penjualan.pangan.nama);
  printf("-> Bulan (1-12): ");
  if (!input_int_werror(&penjualan.bulan, "Angka tidak valid!\n")) {
    fclose(fp_new);
    return;
  }
  if (penjualan.bulan > 12 || penjualan.bulan < 1) {
    printf("Angka tidak valid!\n");
    input_enter();
    fclose(fp_new);
    return;
  }
  printf("-> Tahun: ");
  if (!input_int_werror(&penjualan.tahun, "Angka tidak valid!\n")) {
    fclose(fp_new);
    return;
  }
  printf("-> Berat Terjual (ton): ");
  if (!input_int_werror(&penjualan.berat, "Angka tidak valid!\n")) {
    fclose(fp_new);
    return;
  }
  printf("-> Harga Jual (IDR): ");
  if (!input_int_werror(&penjualan.harga_jual, "Angka tidak valid!\n")) {
    fclose(fp_new);
    return;
  }
  printf("-> Nama Pembeli: ");
  input_string(penjualan.nama_pembeli);

  fseek(fp_new, 0, SEEK_END);
  fwrite(&penjualan, sizeof(Penjualan), 1, fp_new);
  fclose(fp_new);

  printf("Data penjualan berhasil dikirimkan!\n");
  input_enter();
  return;
}

void menu_mandor_rekapan() {
  int pilihan;

  while (true) {
    printf_clear();
    printf("+------ === Laporan Mandor === ------+\n");
    printf("| 1. Lihat Penjualan                 |\n");
    printf("| 2. Lihat Panen                     |\n");
    printf("| 0. Kembali                         |\n");
    printf("+------------------------------------+\n");
    printf("Pilihan: ");

    if (!input_int_werror(&pilihan, "Input tidak valid!\n")) {
      continue;
    }

    switch (pilihan) {
    case 1:
      menu_admin_laporan_penjualan_all();
      break;
    case 2:
      menu_admin_laporan_panen();
      break;
    case 0:
      return;
    default:
      printf("Input tidak valid!\n");
      input_enter();
      break;
    }
  }
}

void sortir_panen(const char *filter, Laporan arr[], const int n,
                  bool ascending) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      bool should_swap = false;

      if (strcmp("nama", filter) == 0) {
        int cmp = strcmp(arr[j].pangan.nama, arr[j + 1].pangan.nama);
        if (ascending)
          should_swap = (cmp > 0); // A to Z
        else
          should_swap = (cmp < 0); // Z to A
      } else {
        if (ascending)
          should_swap = (arr[j].hasil_panen > arr[j + 1].hasil_panen);
        else
          should_swap = (arr[j].hasil_panen < arr[j + 1].hasil_panen);
      }

      if (should_swap) {
        Laporan tmp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = tmp;
      }
    }
  }
}

void sortir_penjualan(const char *filter, Penjualan arr[], const int n,
                      bool ascending) {
  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      bool should_swap = false;

      if (strcmp("nama", filter) == 0) {
        int cmp = strcmp(arr[j].pangan.nama, arr[j + 1].pangan.nama);
        if (ascending)
          should_swap = (cmp > 0); // A to Z
        else
          should_swap = (cmp < 0); // Z to A
      } else if (strcmp("berat", filter) == 0) {
        if (ascending)
          should_swap = (arr[j].berat > arr[j + 1].berat);
        else
          should_swap = (arr[j].berat < arr[j + 1].berat);
      } else { // Harga
        if (ascending)
          should_swap = (arr[j].harga_jual > arr[j + 1].harga_jual);
        else
          should_swap = (arr[j].harga_jual < arr[j + 1].harga_jual);
      }

      if (should_swap) {
        Penjualan tmp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = tmp;
      }
    }
  }
}
