#include "chunk.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

unsigned char* chunk_encode(
    char*** chunk, int width, int height, int depth,
    int* length) {

        const int BLOCK_BITS = 6;
        const int DIM_5 = 32;
        const int SMALL_RUN = 32;
        const int NUMAR_PREA_PREA_MARE = 4096;
        const int GET_FIRST_4_BITS = 8;
        const int GET_LAST_8_BITS = 255;
        const int SET_4_BITS_TO_1 = 15;
        const int SET_8_BITS_TO_1 = 255;

        int dimens = width * height * depth;
        char *v = malloc (dimens * sizeof(char));
        if (!v) {
            printf("Eroare: alocarea dinamica nu a reusit.\n");
            free(v);
            exit(1);
        }
        unsigned char *encode = malloc(dimens * 2 * sizeof(unsigned char));
        if (!encode) {
            printf("Eroare: alocarea dinamica nu a reusit.\n");
            free(encode);
            exit(1);
        }

        int cnts = 0;
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth; k++) {
                for (int i = 0; i < width; i++) {
                    v[cnts++] = chunk[i][j][k];
                }
            }
        }

        int n = 1;
        cnts = 0;
        for (int i = 0; i < dimens - 1; i++) {
            if (v[i] == v[i+1]) {
                n++;
            } else {
                if (n < SMALL_RUN) {
                    unsigned char number = 0;
                    number |= (v[i] << BLOCK_BITS);
                    number |= n;
                    encode[cnts++] = number;
                } else {
                    if (n < NUMAR_PREA_PREA_MARE) {
                        unsigned char number1 = 0, number2 = 0;
                        number1 |= (v[i] << BLOCK_BITS);
                        number1 |= DIM_5;
                        number1 |= (n >> GET_FIRST_4_BITS);
                        encode[cnts++] = number1;
                        number2 = n & GET_LAST_8_BITS;
                        encode[cnts++] = number2;
                    } else {
                        while (n >= NUMAR_PREA_PREA_MARE) {
                        unsigned char number1 = 0, number2 = SET_8_BITS_TO_1;
                        number1 |= (v[i] << BLOCK_BITS);
                        number1 |= DIM_5;
                        number1 |= SET_4_BITS_TO_1;
                        encode[cnts++] = number1;
                        encode[cnts++] = number2;
                        n -= (NUMAR_PREA_PREA_MARE - 1);
                        }
                        if (n < SMALL_RUN) {
                            unsigned char number = 0;
                            number |= (v[i] << BLOCK_BITS);
                            number |= n;
                            encode[cnts++] = number;
                        } else {
                            unsigned char number1 = 0, number2 = 0;
                            number1 |= (v[i] << BLOCK_BITS);
                            number1 |= DIM_5;
                            number1 |= (n >> GET_FIRST_4_BITS);
                            encode[cnts++] = number1;
                            number2 = n & GET_LAST_8_BITS;
                            encode[cnts++] = number2;
                    }
                }
            }
            n = 1;
        }
    }

        if (n < SMALL_RUN) {
            unsigned char number = 0;
            number |= (v[dimens - 1] << BLOCK_BITS);
            number |= n;
            encode[cnts++] = number;
        } else {
            if (n < NUMAR_PREA_PREA_MARE) {
                unsigned char number1 = 0, number2 = 0;
                number1 |= (v[dimens - 1] << BLOCK_BITS);
                number1 |= DIM_5;
                number1 |= (n >> GET_FIRST_4_BITS);
                encode[cnts++] = number1;
                number2 = n & GET_LAST_8_BITS;
                encode[cnts++] = number2;
            } else {
                while (n >= NUMAR_PREA_PREA_MARE) {
                unsigned char number1 = 0, number2 = SET_8_BITS_TO_1;
                number1 |= (v[dimens - 1] << BLOCK_BITS);
                number1 |= DIM_5;
                number1 |= SET_4_BITS_TO_1;
                encode[cnts++] = number1;
                encode[cnts++] = number2;
                n -= (NUMAR_PREA_PREA_MARE - 1);
                }
                if (n < SMALL_RUN) {
                    unsigned char number = 0;
                    number |= (v[dimens - 1] << BLOCK_BITS);
                    number |= n;
                    encode[cnts++] = number;
                } else {
                    unsigned char number1 = 0, number2 = 0;
                    number1 |= (v[dimens - 1] << BLOCK_BITS);
                    number1 |= DIM_5;
                    number1 |= (n >> GET_FIRST_4_BITS);
                    encode[cnts++] = number1;
                    number2 = n & GET_LAST_8_BITS;
                    encode[cnts++] = number2;
            }
        }
    }

        *length = cnts;
        free(v);
        v = NULL;
        encode = realloc(encode, (cnts - 1) * sizeof(unsigned char));
        return encode;
}

char*** chunk_decode(
    unsigned char* code, int width, int height, int depth) {
        int dimens = width * height * depth;

    char ***chunk = malloc(width * sizeof(char*));
    for (int i = 0; i < width; i++) {
        chunk[i] = malloc(height * sizeof(char*));
        for (int j = 0; j < height; j++) {
            chunk[i][j] = malloc(depth * sizeof(char));
        }
    }

    char *v = malloc(dimens * sizeof(char));
        if (!v) {
            printf("Eroare: alocarea dinamica nu a reusit.\n");
            free(v);
            exit(1);
        }

        const int BLOCK_BITS = 6;
        const int GET_RUN_DIMENSION = 5;
        const int SMALL_RUN_LENGTH = 31;
        const int NUMAR_PREA_PREA_MARE_LENGTH = 15;
        const int GET_NUMAR_PREA_PREA_MARE_LENGTH = 8;

        int idx_max = 0;
        int cnts = 0;
        int chunk_cnts = 0;

        while (idx_max < dimens) {
            unsigned char run_curent = code[cnts];
            char block_type = (char)(run_curent >> BLOCK_BITS);
            unsigned char run_dimension = run_curent >> GET_RUN_DIMENSION & 1;

            if (run_dimension == 0) {
                int run_length = run_curent & SMALL_RUN_LENGTH;
                idx_max += run_length;
                for (int i = 0; i < run_length; i++) {
                    v[chunk_cnts++] = block_type;
                }

            cnts++;

            } else {
                int run_length =
                ((run_curent & NUMAR_PREA_PREA_MARE_LENGTH) << GET_NUMAR_PREA_PREA_MARE_LENGTH) | code[cnts + 1];
                idx_max += run_length;
                for (int i = 0; i < run_length; i++) {
                    v[chunk_cnts++] = block_type;
                }
                cnts += 2;
            }
        }

    cnts = 0;
    for (int j = 0; j < height; j++)
        for (int k = 0; k < depth; k++)
            for (int i = 0; i < width; i++)
                chunk[i][j][k] = v[cnts++];

    free(v);
    v = NULL;
    return chunk;
}
