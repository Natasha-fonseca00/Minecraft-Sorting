#ifndef ITEM_H
#define ITEM_H

typedef struct {
    int   id;
    char  name[64];
    char  type[32];
    char  rarity[16];
    float attack;
    float price;
    char  image_url[256];
} Item;

#endif
