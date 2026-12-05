#include <stdio.h>
#include "header.h"

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void ensureBinarySaved(const AlphabetBucket buckets[], int *isBinarySaved) {
    if (!(*isBinarySaved)) {
        printf("File binari belum dibuat. Menyimpan otomatis ke '%s'...\n", BINARY_FILENAME);
        if (saveToBinaryFile(BINARY_FILENAME, buckets)) {
            *isBinarySaved = 1;
        }
    }
}

static void printMenu(void) {
    printf("\nPilihan:\n");
    printf("1) Simpan luaran dalam file binari\n");
    printf("2) Tampilkan maksimum n buah kata (0 < n <= 20)\n");
    printf("3) Cari kata\n");
    printf("4) Selesai\n");
    printf("Pilihan anda: ");
}

int main(void) {
    AlphabetBucket buckets[ALPHABET_COUNT];
    char inputFilename[256];
    int isBinarySaved = 0;
    int choice = 0;

    initBuckets(buckets);

    printf("Masukkan nama file input (txt): ");
    if (scanf("%255s", inputFilename) != 1) {
        printf("[ERROR] main: Input nama file gagal.\n");
        return 1;
    }

    printf("Memproses file '%s'...\n", inputFilename);
    if (!loadTextFile(inputFilename, buckets)) {
        freeBuckets(buckets);
        return 1;
    }

    sortAllBuckets(buckets);
    printf("Selesai! Ditemukan %d kata unik.\n", getTotalUniqueWords(buckets));

    do {
        printMenu();

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Input tidak valid. Masukkan angka 1-4.\n");
            continue;
        }

        if (choice == 1) {
            if (saveToBinaryFile(BINARY_FILENAME, buckets)) {
                isBinarySaved = 1;
                printf("Berhasil disimpan ke '%s'.\n", BINARY_FILENAME);
            }
        } else if (choice == 2) {
            int n = 0;
            ensureBinarySaved(buckets, &isBinarySaved);

            printf("Masukkan nilai n (1-%d): ", MAX_DISPLAY_N);
            if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_DISPLAY_N) {
                clearInputBuffer();
                printf("Nilai n harus antara 1 sampai %d.\n", MAX_DISPLAY_N);
                continue;
            }
            displayTopWordsFromBinary(BINARY_FILENAME, n);
        } else if (choice == 3) {
            char searchWord[MAX_WORD_LEN];
            ensureBinarySaved(buckets, &isBinarySaved);

            printf("Masukkan kata yang dicari: ");
            if (scanf("%63s", searchWord) == 1) {
                searchWordInBinary(BINARY_FILENAME, searchWord);
            }
        } else if (choice == 4) {
            printf("Program selesai.\n");
        } else {
            printf("Pilihan tidak dikenal. Pilih 1-4.\n");
        }
    } while (choice != 4);

    freeBuckets(buckets);
    return 0;
}