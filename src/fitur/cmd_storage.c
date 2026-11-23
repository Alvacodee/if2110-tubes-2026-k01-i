// BELUM DIIMPLEMENTASIKAN: SAVE_ENCRYPTED dan LOAD_ENCRYPTED (B06). Wajib diisi PIC WP6 (Samantha).
#include "fitur/cmd_storage.h"
#include "io/input.h"
#include "io/storage.h"
#include "core/page.h"
#include "core/block.h"
#include "core/tag.h"
#include "core/journal.h"

#include <stdio.h>

CommandResult cmdSave(Journal *journal) {
    Word folder;
    char error[STORAGE_ERROR_SIZE];
    InputStatus status = inputReadText("Masukkan folder penyimpanan:", &folder);
    if(status != INPUT_OK){
        printf("%s\n", inputStatusMessage(status));
        return COMMAND_NO_CHANGE;
    }
    if(storageSave(journal, folder.text, error)){
        journal->dirty = false;
        printf("Penyimpanan berhasil dilakukan!\n"); 
    }
    else{
        printf("Penyimpanan gagal dilakukan: %s\n", error);
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdLoad(Journal *journal) {
    Word folder;
    char error[STORAGE_ERROR_SIZE];
    Journal temporary;
    InputStatus status = inputReadText("Masukkan folder konfigurasi:", &folder);
    if(status != INPUT_OK){
        printf("%s\n", inputStatusMessage(status));
        return COMMAND_NO_CHANGE;
    }
    if(!storageLoad(folder.text, &temporary, error)){
        printf("Pemuatan gagal: %s\n", error);
        printf("Jurnal saat ini tetap digunakan.\n");
        return COMMAND_NO_CHANGE;
    }
    printf("Konfigurasi berhasil dibaca: %d halaman, %d blok, %d tag.\n", pageStoreCount(temporary.pages),
           blockStoreCount(temporary.blocks), tagStoreCount(temporary.tags));
    if(inputConfirm("Ganti jurnal saat ini? (Y/N)")){
        journalReplace(journal, &temporary);
        journal->dirty = false;
        printf("Jurnal berhasil dimuat.\n");
    }
    else{
        journalDestroy(&temporary);
        printf("Jurnal saat ini tetap digunakan.\n");
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdSaveEncrypted(Journal *journal) {
    Word folder;
    char error[STORAGE_ERROR_SIZE];
    InputStatus status = inputReadText("Masukkan folder penyimpanan:", &folder);
    if(status != INPUT_OK){
        printf("%s\n", inputStatusMessage(status));
        return COMMAND_NO_CHANGE;
    }
    Word key;
    InputStatus keyStatus = inputReadText("Masukkan kunci enkripsi:", &key);
    if(keyStatus != INPUT_OK){
        printf("%s\n", inputStatusMessage(keyStatus));
        return COMMAND_NO_CHANGE;
    }
    if(key.text[0] == '\0'){
        printf("Kunci ekripsi tidak boleh kosong.\n");
        return COMMAND_NO_CHANGE;
    }
    if(storageSaveEncrypted(journal, folder.text, key.text, error)){
        journal->dirty = false;
        printf("Penyimpanan berhasil dilakukan!\n"); 
    }
    else{
        printf("Penyimpanan gagal dilakukan: %s\n", error);
    }
    return COMMAND_NO_CHANGE;
}

CommandResult cmdLoadEncrypted(Journal *journal) {
    Word folder;
    char error[STORAGE_ERROR_SIZE];
    Journal temporary;
    InputStatus status = inputReadText("Masukkan folder konfigurasi:", &folder);
    if(status != INPUT_OK){
        printf("%s\n", inputStatusMessage(status));
        return COMMAND_NO_CHANGE;
    }
    Word key;
    InputStatus keyStatus = inputReadText("Masukkan kunci dekripsi:", &key);
    if(keyStatus != INPUT_OK){
        printf("%s\n", inputStatusMessage(keyStatus));
        return COMMAND_NO_CHANGE;
    }
    if(key.text[0] == '\0'){
        printf("Kunci ekripsi tidak boleh kosong.\n");
        return COMMAND_NO_CHANGE;
    }
    if(storageLoadEncrypted(folder.text, key.text, &temporary, error)){
        printf("Konfigurasi berhasil dibaca: %d halaman, %d blok, %d tag.\n", pageStoreCount(temporary.pages),
           blockStoreCount(temporary.blocks), tagStoreCount(temporary.tags));
        if(inputConfirm("Ganti jurnal saat ini? (Y/N)")){
            journalReplace(journal, &temporary);
            journal->dirty = false;
            printf("Jurnal berhasil dimuat.\n");
        }
        else{
            journalDestroy(&temporary);
            printf("Jurnal saat ini tetap digunakan.\n");
        } 
    }
    else{
       printf("Pemuatan gagal: %s\n", error);
       printf("Jurnal saat ini tetap digunakan.\n");
       return COMMAND_NO_CHANGE;
    }
    return COMMAND_NO_CHANGE;
}
