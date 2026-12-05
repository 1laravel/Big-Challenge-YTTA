#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "header.h"

int saveToBinaryFile(const char *binFilename, const AlphabetBucket buckets[]) {
    FILE *fp = fopen(binFilename, "wb");
    int totalUnique;
    int i, j;

    if (fp == NULL) {
        printf("[ERROR] saveToBinaryFile: Gagal membuat file '%s'.\n", binFilename);
        return 0;
    }

    /* Header: total seluruh kata unik dari a sampai z */
    totalUnique = getTotalUniqueWords(buckets);
    fwrite(&totalUnique, sizeof(int), 1, fp);

    /* Data per abjad: [abjad][jumlah_kata], lalu per kata: [panjang][kata][frekuensi] */
    for (i = 0; i < ALPHABET_COUNT; i++) {
        char letter = (char)('a' + i);
        int wordCount = buckets[i].count;

        fwrite(&letter, sizeof(char), 1, fp);
        fwrite(&wordCount, sizeof(int), 1, fp);

        for (j = 0; j < wordCount; j++) {
            const WordItem *item = &buckets[i].items[j];
            fwrite(&item->length, sizeof(int), 1, fp);
            fwrite(item->word, sizeof(char), (size_t)item->length, fp);
            fwrite(&item->freq, sizeof(int), 1, fp);
        }
    }

    fclose(fp);
    return 1;
}

void displayTopWordsFromBinary(const char *binFilename, int n) {
    FILE *fp = fopen(binFilename, "rb");
    int totalUnique = 0;
    int i, j;

    if (fp == NULL) {
        printf("[ERROR] displayTopWordsFromBinary: Gagal membuka '%s'.\n", binFilename);
        return;
    }

    fread(&totalUnique, sizeof(int), 1, fp);

    for (i = 0; i < ALPHABET_COUNT; i++) {
        char letter = 0;
        int wordCount = 0;

        fread(&letter, sizeof(char), 1, fp);
        fread(&wordCount, sizeof(int), 1, fp);

        printf("%c\t{", letter);
        for (j = 0; j < wordCount; j++) {
            int len = 0;
            int freq = 0;
            char word[MAX_WORD_LEN];

            fread(&len, sizeof(int), 1, fp);
            fread(word, sizeof(char), (size_t)len, fp);
            word[len] = '\0';
            fread(&freq, sizeof(int), 1, fp);

            if (j < n) {
                if (j > 0) {
                    printf(", ");
                }
                printf("%s (%d)", word, freq);
            }
        }
        printf("}\n");
    }

    printf("Total kata unik: %d\n", totalUnique);
    fclose(fp);
}

void searchWordInBinary(const char *binFilename, const char *rawQuery) {
    FILE *fp = fopen(binFilename, "rb");
    char query[MAX_WORD_LEN];
    int totalUnique = 0;
    int i, j;
    int found = 0;

    if (fp == NULL) {
        printf("[ERROR] searchWordInBinary: Gagal membuka '%s'.\n", binFilename);
        return;
    }

    /* Normalisasi kata pencarian ke huruf kecil */
    strncpy(query, rawQuery, MAX_WORD_LEN - 1);
    query[MAX_WORD_LEN - 1] = '\0';
    for (i = 0; query[i] != '\0'; i++) {
        query[i] = (char)tolower((unsigned char)query[i]);
    }

    fread(&totalUnique, sizeof(int), 1, fp);

    for (i = 0; i < ALPHABET_COUNT; i++) {
        char letter = 0;
        int wordCount = 0;

        fread(&letter, sizeof(char), 1, fp);
        fread(&wordCount, sizeof(int), 1, fp);

        for (j = 0; j < wordCount; j++) {
            int len = 0;
            int freq = 0;
            char word[MAX_WORD_LEN];

            fread(&len, sizeof(int), 1, fp);
            fread(word, sizeof(char), (size_t)len, fp);
            word[len] = '\0';
            fread(&freq, sizeof(int), 1, fp);

            if (letter == query[0] && strcmp(word, query) == 0) {
                printf("%s: abjad %c, frekuensi %d, peringkat ke-%d\n",
                       word, letter, freq, j + 1);
                found = 1;
            }
        }
    }

    if (!found) {
        printf("Kata '%s' tidak ditemukan dalam data.\n", query);
    }

    fclose(fp);
}