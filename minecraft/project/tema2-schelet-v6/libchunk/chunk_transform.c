#include "chunk.h"
#include <stdlib.h>

const int NUMAR_ASTRONOMIC = 100;

char*** chunk_rotate_y(
    char*** chunk, int width, int height, int depth) {
        int width_nou = depth;
        int depth_nou = width;
        char*** chunk_nou = calloc(width_nou, sizeof(char**));
        for (int i = 0; i < width_nou; i++) {
            chunk_nou[i] = calloc(height, sizeof(char*));
            for (int j = 0; j < height; j++) {
                chunk_nou[i][j] = calloc(depth_nou, sizeof(char));
            }
        }
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                for (int k = 0; k < depth; k++) {
                    chunk_nou[width_nou - 1 - k][j][i] = chunk[i][j][k];
                }
            }
        }
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                free(chunk[i][j]);
            }
            free(chunk[i]);
        }
        free(chunk);
        chunk = calloc(width_nou, sizeof(char**));
        for (int i = 0; i < width_nou; i++) {
            chunk[i] = calloc(height, sizeof(char*));
            for (int j = 0; j < height; j++) {
                chunk[i][j] = calloc(depth_nou, sizeof(char));
            }
        }

        for (int i = 0; i < width_nou; i++) {
            for (int j = 0; j < height; j++) {
                for (int k = 0; k < depth_nou; k++) {
                    chunk[i][j][k] = chunk_nou[i][j][k];
                }
            }
        }
        for (int i = 0; i < width_nou; i++) {
            for (int j = 0; j < height; j++) {
                free(chunk_nou[i][j]);
            }
            free(chunk_nou[i]);
        }
        free(chunk_nou);
        return chunk;
}

///////////

char*** aplicam_gravitatie_pe_plan(char*** chunk, int y_maxim, int x,
    int height, int z, char block, int width, int depth) {
    int dx[] = {1, -1, 0, 0};
    int dz[] = {0, 0, 1, -1};
    chunk[x][height][z] = 0;
    chunk[x][height - y_maxim][z] = block;
    for (int i = 0; i < 4; i++) {
        int x_nou = x + dx[i];
        int z_nou = z + dz[i];
        if (x_nou >= 0 && x_nou < width && z_nou >= 0
        && z_nou < depth && chunk[x_nou][height][z_nou] == -1) {
            aplicam_gravitatie_pe_plan(chunk, y_maxim, x_nou, height, z_nou, block, width, depth);
        }
    }
    return chunk;
}

char*** deplasare_pe_sectiune_obiect(char*** chunk, int* y_maxim, int x,
    int height, int z, char block, int width, int depth) {
        int dx[] = {1, -1, 0, 0};
        int dz[] = {0, 0, 1, -1};
        int cnt = 0;
        for (int j = height - 1; j >= 0; j--) {
            if (chunk[x][j][z] == 0)
                cnt++;
            else
                break;
        }
        if (cnt < *y_maxim)
            *y_maxim = cnt;
        chunk[x][height][z] = -1;
        for (int i = 0; i < 4; i++) {
            int x_nou = x + dx[i];
            int z_nou = z + dz[i];
            if (x_nou >= 0 && x_nou < width && z_nou >= 0 && z_nou < depth && chunk[x_nou][height][z_nou] == block)
                chunk = deplasare_pe_sectiune_obiect(chunk, y_maxim, x_nou, height, z_nou, block, width, depth);
        }
    return chunk;
}

char*** deplasare_pe_sectiune_obiect_antigrav(char*** chunk, int x,
    int height, int z, char block, int width, int depth) {
        int dx[] = {1, -1, 0, 0};
        int dz[] = {0, 0, 1, -1};
        chunk[x][height][z] = -1;
        for (int i = 0; i < 4; i++) {
            int x_nou = x + dx[i];
            int z_nou = z + dz[i];
            if (x_nou >= 0 && x_nou < width && z_nou >= 0 && z_nou < depth && chunk[x_nou][height][z_nou] == block)
                chunk = deplasare_pe_sectiune_obiect_antigrav(chunk, x_nou, height, z_nou, block, width, depth);
        }
    return chunk;
}

/// numai credinta in Dumnezeu ne scapa

char*** aplicam_antigravitatie_pe_plan(char*** chunk, int y_maxim, int height_block,
    int x, int height, int z, char block, int width, int depth) {
    int dx[] = {1, -1, 0, 0};
    int dz[] = {0, 0, 1, -1};
    chunk[x][height][z] = 0;
    chunk[x][height_block][z] = block;
    for (int i = 0; i < 4; i++) {
        int x_nou = x + dx[i];
        int z_nou = z + dz[i];
        if (x_nou >= 0 && x_nou < width && z_nou >= 0 &&
        z_nou < depth && chunk[x_nou][height][z_nou] == -1) {
            chunk = aplicam_antigravitatie_pe_plan(chunk, y_maxim, height_block,
            x_nou, height, z_nou, block, width, depth);
        }
    }
    return chunk;
}

char*** antigravitatie(char*** chunk, int* y_maxim, int x,
    int height, int z, char block, int width, int height_chunk, int depth,
    int *exista_block_strain, int *i_block, int *k_block, char *block_strain) {
        int dx[] = {1, -1, 0, 0};
        int dz[] = {0, 0, 1, -1};
        int cnt = 0;
        for (int i = height + 1; i < height_chunk; i++) {
            if (chunk[x][i][z] == 0) {
                cnt++;
            } else if (chunk[x][i][z] == block) {
                if (*y_maxim > cnt)
                    *y_maxim = cnt;
                break;
            } else {
                *exista_block_strain = i;
                *i_block = x;
                *k_block = z;
                *block_strain = chunk[x][i][z];
                break;
            }
        }
        chunk[x][height][z] = -1;
        for (int i = 0; i < 4; i++) {
            int x_nou = x + dx[i];
            int z_nou = z + dz[i];
            if (x_nou >= 0 && x_nou < width && z_nou >= 0 &&
            z_nou < depth && chunk[x_nou][height][z_nou] == block)
            chunk = antigravitatie(chunk, y_maxim, x_nou, height, z_nou,
            block, width, height_chunk, depth, exista_block_strain, i_block,
            k_block, block_strain);
        }
    return chunk;
}

char*** greseala_inlocuim_la_loc(char*** chunk, int x, int height,
int z, char block, int width, int depth) {
    int dx[] = {1, -1, 0, 0};
    int dz[] = {0, 0, 1, -1};
    chunk[x][height][z] = block;
    for (int i = 0; i < 4; i++) {
        int x_nou = x + dx[i];
        int z_nou = z + dz[i];
        if (x_nou >= 0 && x_nou < width && z_nou >= 0 &&
        z_nou < depth && chunk[x_nou][height][z_nou] == -1) {
            chunk = greseala_inlocuim_la_loc(chunk, x_nou, height, z_nou,
            block, width, depth);
        }
    }
    return chunk;
}

char*** chunk_apply_gravity(
    char*** chunk, int width, int height, int depth, int* new_height) {
        char*** chunk_copie = calloc(width, sizeof(char**));
        for (int i = 0; i < width; i++) {
            chunk_copie[i] = calloc(height, sizeof(char*));
            for (int j = 0; j < height; j++) {
                chunk_copie[i][j] = calloc(depth, sizeof(char));
            }
        }
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                for (int k = 0; k < depth; k++) {
                    chunk_copie[i][j][k] = chunk[i][j][k];
                }
            }
        }
        for (int j = 0; j < height; j++) {
            for (int i = 0; i < width; i++) {
                for (int k = 0; k < depth; k++) {
                    if (chunk_copie[i][j][k] > 0) {
                        int y_maxim = NUMAR_ASTRONOMIC;
                        char block = chunk_copie[i][j][k];
                        chunk_copie = deplasare_pe_sectiune_obiect(chunk_copie,
                        &y_maxim, i, j, k, block, width, depth);
                        chunk_copie = aplicam_gravitatie_pe_plan(chunk_copie,
                        y_maxim, i, j, k, block, width, depth);
                    }
                }
            }
        }
        int crestere_anterioara = 0;
        int numar_schimbari_anterioare = 0;
        for (int j = height - 2; j >= 0; j--) {
            for (int i = 0; i < width; i++) {
                for (int k = 0; k < depth; k++) {
                    if (chunk_copie[i][j][k] > 0) {
                        int keye = 0;
                        int y_maxim = NUMAR_ASTRONOMIC;
                        char block = chunk_copie[i][j][k];
                        int exista_block_strain = 0;
                        int i_block = -1, k_block = -1;
                        char block_strain = 0;
                        chunk_copie = antigravitatie(chunk_copie, &y_maxim, i, j, k,
                                    block, width, height, depth,
                                    &exista_block_strain, &i_block, &k_block,
                                    &block_strain);
                        if (y_maxim < NUMAR_ASTRONOMIC && y_maxim != 0) {
                            if (exista_block_strain &&
                            exista_block_strain < y_maxim + j) {
                                int deplasare_block_strain = j + y_maxim +
                                (exista_block_strain - j - 2) + crestere_anterioara;
                                chunk_copie = deplasare_pe_sectiune_obiect_antigrav(chunk_copie,
                                i_block, exista_block_strain, k_block, block_strain, width, depth);
                                chunk_copie = aplicam_antigravitatie_pe_plan(chunk_copie,
                                y_maxim, deplasare_block_strain, i_block, exista_block_strain,
                                k_block, block_strain, width, depth);
                                keye = 1;
                                numar_schimbari_anterioare++;
                                crestere_anterioara = 0;
                                crestere_anterioara = crestere_anterioara +
                                exista_block_strain - j - numar_schimbari_anterioare;
                            }
                            int ceva = 0;
                            int deplasare_block_vechi = y_maxim + j;
                            chunk_copie = aplicam_antigravitatie_pe_plan(chunk_copie,
                            ceva, deplasare_block_vechi, i, j, k, block, width, depth);
                        } else {
                            chunk_copie = greseala_inlocuim_la_loc(chunk_copie, i,
                            j, k, block, width, depth);
                        }
                        if (keye) {
                            j = j + 2 + numar_schimbari_anterioare;
                        }
                    }
                }
            }
        }
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                for (int k = 0; k < depth; k++) {
                    chunk[i][j][k] = chunk_copie[i][j][k];
                }
            }
        }
        int height_temp = height;
        for (int j = 0; j < height; j++) {
            int nu_avem_obiect = 1;
            for (int i = 0; i < width; i++) {
                for (int k = 0; k < depth; k++) {
                    if (chunk[i][j][k] > 0)
                        nu_avem_obiect = 0;
                }
            }
            if (nu_avem_obiect) {
                height_temp--;
            }
        }
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                free(chunk_copie[i][j]);
            }
            free(chunk_copie[i]);
        }
        free(chunk_copie);
        *new_height = height_temp;
        return chunk;
}
