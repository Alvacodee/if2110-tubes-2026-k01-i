#include "io/cipher.h"


unsigned char cipherXor(XorCtx *info, unsigned char text){
    unsigned char result = text^info->key[info->position % info->keyLength];
    info->position ++;
    return result;
}

char decodeXor(char c , void *context){
    return(char)cipherXor((XorCtx *)context, (unsigned char)c);
}
