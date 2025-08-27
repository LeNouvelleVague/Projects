#include "chunk.h"

int patrat(int x) {
    return x * x;
}

int min(int x, int y) {
    if (x > y)
        return y;
    return x;
}

int max(int x, int y) {
    if (x > y)
        return x;
    return y;
}

int interior_chunk(int width, int height, int depth, int x, int y, int z) {
    if (x >= 0 && x < width && y >= 0 && y < height && z >= 0 && z < depth)
        return 1;
    return 0;
}
int interior_sfera(int x_centru, int y_centru, int z_centru, double r, int x, int y, int z) {
    if (r * r >= (double)(patrat(x_centru - x) + patrat(y_centru - y) + patrat(z_centru - z)))
        return 1;
    return 0;
}

char*** chunk_place_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        if (interior_chunk(width, height, depth, x, y, z))
            chunk[x][y][z] = block;
        return chunk;
}

char*** chunk_fill_cuboid(
    char*** chunk, int width, int height, int depth,
    int x0, int y0, int z0, int x1, int y1, int z1, char block) {
        for (int i = min(x0, x1); i <= max(x0, x1); i++) {
            for (int j = min(y0, y1); j <= max(y0, y1); j++) {
                for (int k = min(z0, z1); k <= max(z0, z1); k++) {
                    chunk = chunk_place_block(chunk, width, height, depth, i, j, k, block);
                }
            }
        }
    return chunk;
}

char*** chunk_fill_sphere(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, double radius, char block) {
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                for (int k = 0; k < depth; k++) {
                    if (interior_sfera(x, y, z, radius, i, j, k)) {
                        chunk_place_block(chunk, width, height, depth, i, j, k, block);
                    }
                }
            }
        }
    return chunk;
}
