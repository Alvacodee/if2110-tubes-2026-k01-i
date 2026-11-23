#ifndef IO_CIPHER_H
#define IO_CIPHER_H

// XOR per byte dengan kunci berulang. position diulang ke 0 di awal setiap file.
// Dekripsi dipasang lewat charMachineSetDecoder karena file sementara dilarang.

typedef struct{
    const char *key;
    int keyLength;
    int position;
} XorCtx;
unsigned char cipherXor(XorCtx *info, unsigned char text);
char decodeXor(char c , void *context);
#endif
