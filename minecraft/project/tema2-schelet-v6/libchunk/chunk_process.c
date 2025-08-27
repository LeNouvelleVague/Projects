#include "chunk.h"
#include <stdlib.h>

const int SIX = 6;
const double RAZA_BUNA = 1.5;

struct coord_block {
    int x, y, z;
};

char*** chunk_fill_parse(char*** chunk, int x, int y,
    int z, int* dx, int* dy, int* dz,
    char block, char inlocuim, int width, int height, int depth) {
    if (chunk[x][y][z] == inlocuim) {
        chunk_place_block(chunk, width, height, depth, x, y, z, block);
        for (int i = 0; i < SIX; i++) {
            int x_new = x + dx[i];
            int y_new = y + dy[i];
            int z_new = z + dz[i];
            if (x_new >= 0 && x_new < width &&  y_new >= 0 && y_new < height
            && z_new >= 0 && z_new < depth) {
                chunk = chunk_fill_parse(chunk, x_new, y_new,
                z_new, dx, dy, dz, block, inlocuim, width, height, depth);
            }
        }
    }
    return chunk;
}

char*** chunk_shell(
    char*** chunk, int width, int height, int depth,
    char target_block, char shell_block) {
        int cnt = 0;
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                for (int k = 0; k < depth; k++) {
                    if (chunk[i][j][k] == target_block)
                        cnt++;
                }
            }
        }
        struct coord_block* coord_target_block =
        (struct coord_block*)calloc(cnt, sizeof(*coord_target_block));
        int block_curent = 0;
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                for (int k = 0; k < depth; k++) {
                    if (chunk[i][j][k] == target_block) {
                        coord_target_block[block_curent].x = i;
                        coord_target_block[block_curent].y = j;
                        coord_target_block[block_curent].z = k;
                        block_curent++;
                    }
                }
            }
        }
        for (int i = 0; i < cnt; i++) {
            chunk = chunk_fill_sphere(chunk, width, height,
                depth, coord_target_block[i].x,
                coord_target_block[i].y, coord_target_block[i].z, RAZA_BUNA,
                shell_block);
                // 3>1.5^2>2
        }
        for (int i = 0; i < cnt; i++)
            chunk[coord_target_block[i].x][coord_target_block[i].y]
                [coord_target_block[i].z] = target_block;
        free(coord_target_block);
        return chunk;
}

char*** chunk_fill_xz(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        int dx[] = {1, -1, 0, 0, 0, 0};
        int dy[] = {0, 0, 0, 0, 0, 0};
        int dz[] = {0, 0, 0, 0, 1, -1};
        char inlocuim = chunk[x][y][z];
        chunk = chunk_fill_parse(chunk, x, y, z, dx, dy, dz,
            block, inlocuim, width, height, depth);
        return chunk;
}

char*** chunk_fill(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        char inlocuim = chunk[x][y][z];
        int dx[] = {1, -1, 0, 0, 0, 0};
        int dy[] = {0, 0, 1, -1, 0, 0};
        int dz[] = {0, 0, 0, 0, 1, -1};
        chunk = chunk_fill_parse(chunk, x, y, z, dx, dy, dz,
            block, inlocuim, width, height, depth);
        return chunk;
}
