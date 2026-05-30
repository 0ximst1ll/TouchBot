//
// Created by Developer on 2020-03-18.
//

#include <stdint.h>
#include <cstring>
#include "rc4.h"

void rc4_crypt(unsigned char *data, size_t len, const char* crypt_key){
    int i = 0, j = 0, t = 0;
    unsigned long k = 0;
    uint8_t sbox[256];
    uint8_t tmp;

    int key_len = strlen(crypt_key);

    for (i = 0; i < 256; i++){
        sbox[i] = i;
    }
    for (i = 0; i < 256; i++){
        j = (j + sbox[i] + crypt_key[i % key_len]) % 256;
        tmp = sbox[i];
        sbox[i] = sbox[j];
        sbox[j] = tmp;
    }


    i, j = 0;
    for (k = 0; k < len; k++){
        i = (i + 1) % 256;
        j = (j + sbox[i]) % 256;
        tmp = sbox[i];
        sbox[i] = sbox[j];
        sbox[j] = tmp;
        t = (sbox[i] + sbox[j]) % 256;
        data[k] ^= sbox[t];
    }
}

