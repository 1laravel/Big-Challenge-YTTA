#include <string.h>
#include "header.h"

/* Menentukan apakah kata 'a' harus berada di depan kata 'b' */
static int shouldComeBefore(const WordItem *a, const WordItem *b) {
    /* 1. Frekuensi lebih besar di depan (descending) */
    if (a->freq != b->freq) {
        return a->freq > b->freq;
    }
    /* 2. Jika frekuensi sama, kata lebih panjang di depan (descending) */
    if (a->length != b->length) {
        return a->length > b->length;
    }
    /* 3. Jika frekuensi & panjang sama, urutan alfabetis a-z (ascending) */
    return strcmp(a->word, b->word) < 0;
}

/* Selection Sort untuk setiap bucket abjad (a-z) */
void sortAllBuckets(AlphabetBucket buckets[]) {
    int b, i, j, bestIdx;
    WordItem temp;

    for (b = 0; b < ALPHABET_COUNT; b++) {
        int n = buckets[b].count;

        for (i = 0; i < n - 1; i++) {
            bestIdx = i;

            for (j = i + 1; j < n; j++) {
                if (shouldComeBefore(&buckets[b].items[j], &buckets[b].items[bestIdx])) {
                    bestIdx = j;
                }
            }

            /* Tukar posisi jika ditemukan elemen yang lebih prioritas */
            if (bestIdx != i) {
                temp = buckets[b].items[i];
                buckets[b].items[i] = buckets[b].items[bestIdx];
                buckets[b].items[bestIdx] = temp;
            }
        }
    }
}