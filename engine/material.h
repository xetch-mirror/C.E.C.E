#ifndef CECE_MATERIAL_H
#define CECE_MATERIAL_H
#include "../types.h"
typedef struct {
    int count[2][7];
    int value[2];
    int nonpawn[2];
} Material;
extern const int piece_val[7];
void material_count(const Pos *p, Material *m);
void material_print(const Pos *p);
#endif