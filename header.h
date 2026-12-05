#ifndef PROGRAM_H
#define PROGRAM_H

/* ===================== KONFIGURASI & KONSTANTA ===================== */
#define ALPHABET_COUNT   26
#define MAX_WORD_LEN     64
#define MIN_WORD_LEN     4
#define MAX_DISPLAY_N    20
#define LINE_BUFFER_SIZE 65536
#define INITIAL_CAPACITY 32
#define BINARY_FILENAME  "output.bin"

/* ===================== STRUKTUR DATA ===================== */
typedef struct {
    char word[MAX_WORD_LEN];
    int length;
    int freq;
} WordItem;

typedef struct {
    WordItem *items;
    int count;
    int capacity;
} AlphabetBucket;

/* ===================== PROTOTIPE MODUL TEXTFILE ===================== */
void initBuckets(AlphabetBucket buckets[]);
void freeBuckets(AlphabetBucket buckets[]);
int getTotalUniqueWords(const AlphabetBucket buckets[]);
int loadTextFile(const char *filename, AlphabetBucket buckets[]);

/* ===================== PROTOTIPE MODUL SORTING ===================== */
void sortAllBuckets(AlphabetBucket buckets[]);

/* ===================== PROTOTIPE MODUL BINFILE ===================== */
int saveToBinaryFile(const char *binFilename, const AlphabetBucket buckets[]);
void displayTopWordsFromBinary(const char *binFilename, int n);
void searchWordInBinary(const char *binFilename, const char *rawQuery);

#endif /* PROGRAM_H */