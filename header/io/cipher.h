#ifndef IO_CIPHER_H
#define IO_CIPHER_H

// TODO WP6 (Samantha): enkripsi per karakter untuk SAVE_ENCRYPTED/LOAD_ENCRYPTED (B06).
// Dekripsi dipasang lewat charMachineSetDecoder karena file sementara dilarang. Newline tidak diubah.

typedef struct{
    const char *key;
    int keyLength;
    int position;
} xorCtx;
unsigned char cipherXor(xorCtx *info, unsigned char text);
char decodeXor(char c , void *context);
#endif
