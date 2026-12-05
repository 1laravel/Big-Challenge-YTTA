#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "header.h"

/* ===================== MANAJEMEN BUCKET ===================== */
void initBuckets(AlphabetBucket buckets[]) {
    int i;
    for (i = 0; i < ALPHABET_COUNT; i++) {
        buckets[i].items = NULL;
        buckets[i].count = 0;
        buckets[i].capacity = 0;
    }
}

void freeBuckets(AlphabetBucket buckets[]) {
    int i;
    for (i = 0; i < ALPHABET_COUNT; i++) {
        free(buckets[i].items);
        buckets[i].items = NULL;
        buckets[i].count = 0;
        buckets[i].capacity = 0;
    }
}

int getTotalUniqueWords(const AlphabetBucket buckets[]) {
    int total = 0;
    int i;
    for (i = 0; i < ALPHABET_COUNT; i++) {
        total += buckets[i].count;
    }
    return total;
}

/* ===================== PARSING & TOKENISASI ===================== */
static void addWordToBucket(AlphabetBucket *bucket, const char *word) {
    int i;
    WordItem *newItems;
    int newCap;

    /* Jika kata sudah ada, tambah frekuensinya */
    for (i = 0; i < bucket->count; i++) {
        if (strcmp(bucket->items[i].word, word) == 0) {
            bucket->items[i].freq++;
            return;
        }
    }

    /* Perbesar array dinamis jika kapasitas penuh */
    if (bucket->count >= bucket->capacity) {
        newCap = (bucket->capacity == 0) ? INITIAL_CAPACITY : bucket->capacity * 2;
        newItems = (WordItem *)realloc(bucket->items, (size_t)newCap * sizeof(WordItem));
        if (newItems == NULL) {
            printf("[ERROR] addWordToBucket: Gagal mengalokasikan memori.\n");
            exit(1);
        }
        bucket->items = newItems;
        bucket->capacity = newCap;
    }

    /* Masukkan kata baru */
    strncpy(bucket->items[bucket->count].word, word, MAX_WORD_LEN - 1);
    bucket->items[bucket->count].word[MAX_WORD_LEN - 1] = '\0';
    bucket->items[bucket->count].length = (int)strlen(bucket->items[bucket->count].word);
    bucket->items[bucket->count].freq = 1;
    bucket->count++;
}

static void cleanAndTokenizeText(char *text, AlphabetBucket buckets[]) {
    int i;
    char *token;
    int len;
    int bucketIndex;

    /* Huruf jadi lowercase; tanda baca, angka, & simbol jadi spasi */
    for (i = 0; text[i] != '\0'; i++) {
        unsigned char ch = (unsigned char)text[i];
        if (isalpha(ch)) {
            text[i] = (char)tolower(ch);
        } else {
            text[i] = ' ';
        }
    }

    /* Pecah jadi kata-kata menggunakan strtok */
    token = strtok(text, " ");
    while (token != NULL) {
        len = (int)strlen(token);
        if (len >= MIN_WORD_LEN && len < MAX_WORD_LEN) {
            bucketIndex = token[0] - 'a';
            if (bucketIndex >= 0 && bucketIndex < ALPHABET_COUNT) {
                addWordToBucket(&buckets[bucketIndex], token);
            }
        }
        token = strtok(NULL, " ");
    }
}

int loadTextFile(const char *filename, AlphabetBucket buckets[]) {
    FILE *fp = fopen(filename, "r");
    char *lineBuffer;
    int inBody = 0;

    if (fp == NULL) {
        printf("[ERROR] loadTextFile: File '%s' tidak dapat dibuka.\n", filename);
        return 0;
    }

    lineBuffer = (char *)malloc(LINE_BUFFER_SIZE);
    if (lineBuffer == NULL) {
        printf("[ERROR] loadTextFile: Gagal alokasi buffer baris.\n");
        fclose(fp);
        return 0;
    }

    /* Baca baris demi baris, ambil hanya isi di antara <body> ... </body> */
    while (fgets(lineBuffer, LINE_BUFFER_SIZE, fp) != NULL) {
        char *cursor = lineBuffer;

        while (*cursor != '\0') {
            if (!inBody) {
                char *bodyStart = strstr(cursor, "<body>");
                if (bodyStart == NULL) {
                    break;
                }
                inBody = 1;
                cursor = bodyStart + 6; /* Lompati tag "<body>" */
            } else {
                char *bodyEnd = strstr(cursor, "</body>");
                if (bodyEnd != NULL) {
                    *bodyEnd = '\0';
                    cleanAndTokenizeText(cursor, buckets);
                    inBody = 0;
                    cursor = bodyEnd + 7; /* Lompati tag "</body>" */
                } else {
                    cleanAndTokenizeText(cursor, buckets);
                    break;
                }
            }
        }
    }

    free(lineBuffer);
    fclose(fp);
    return 1;
}