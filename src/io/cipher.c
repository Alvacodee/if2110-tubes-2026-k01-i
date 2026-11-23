#include "io/cipher.h"


unsigned char cipherXor(xorCtx *info, unsigned char text){
    unsigned char result = text^info->key[info->position % info->keyLength];
    info->position ++;
    return result;
}

char decodeXor(char c , void *context){
    return(char)cipherXor((xorCtx *)context, (unsigned char)c);
}
