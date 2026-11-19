
#include "io/storage.h"

#include <sys/stat.h>

#include "utils/str.h"
#include "core/page.h"
#include "core/tag.h"
#include "io/csv.h"
#include "core/block.h"
#include "core/link.h"

typedef struct {
    const PageStore *store;
    FILE *file;
} SavePageCtx;

//HELPER SAVE
bool saveWorkspace(const Journal *journal, char *path){
    FILE *file = fopen(path, "w");
    if(file == NULL){
        return false;
    }
    fprintf(file, "schema_version,next_page_id,next_block_id,next_tag_id\n");
    fprintf(file, "1,%d,%d,%d\n", journal->nextPageId, journal->nextBlockId, journal->nextTagId); 
    fclose(file);
    return true;
}


void takeInfoPages(int pageId, int depth, void *context){
    SavePageCtx *data = (SavePageCtx *)context;
    (void)depth;
    const char *title = pageGetTitle(data->store, pageId);
    int parentId = pageGetParent(data->store, pageId);
    fprintf(data->file, "P%d,P%d,", pageId, parentId);
    csvWrite(data->file, title);
    fprintf(data->file, "\n");
}

bool savePages(const Journal *journal, char *path){
    FILE *file = fopen(path, "w");
    if (file == NULL){
        return false;
    }
    fprintf(file, "page_id,parent_id,title\n");
    SavePageCtx data = {journal->pages, file};
    pageForEach(journal->pages, takeInfoPages, &data);
    fclose(file);
    return true;
}

void takeInfoBlock(const Block *block, int position, void *context){
    FILE *file = (FILE *)context;
    const char *type;
    if(block->type == BLOCK_TEXT){
        type = "text";
    }
    else{
        type = "check";
    }
    fprintf(file,"B%d,P%d,%d,%s,",block->id, block->pageId, position, type);
    csvWrite(file, block->text);
    fprintf(file,",%d\n", block->checked);

}

bool saveBlocks( const Journal *journal, char *path){
    FILE *file = fopen(path, "w");
    if(file == NULL){
        return false;
    }
    fprintf(file, "block_id,page_id,position,type,text,checked\n");
    blockForEach(journal->blocks, takeInfoBlock, file);
    fclose(file);
    return true;
}

void takeInfoLink(int sourceId, int targetId, void *context){
    FILE *file = (FILE *)context;
    fprintf(file, "P%d,P%d\n", sourceId, targetId);
}
bool saveLink(const Journal *journal, char *path){
    FILE *file = fopen(path, "w");
    if(file == NULL){
        return false;
    }
    fprintf(file,"source_id,target_id\n");
    linkForEach(journal->links, takeInfoLink, file);
    fclose(file);
    return true;
}

void takeInfoTag(int tagId, const char *name, void *context){
    FILE *file = (FILE *)context;
    fprintf(file, "T%d,", tagId);
    csvWrite(file, name);
    fprintf(file, "\n");
}

bool saveTag(const Journal *journal, char *path){
    FILE *file = fopen(path, "w");
    if(file == NULL){
        return false;
    }
    fprintf(file, "tag_id,name\n");
    tagForEach(journal->tags, takeInfoTag, file);
    fclose(file);
    return true;
}

void takeInfoPageTag(int pageId, int tagId, void *context){
    FILE *file = (FILE *)context;
    fprintf(file, "P%d,T%d\n", pageId, tagId);
}
bool saveRelation( const Journal *journal, char *path){
    FILE *file = fopen(path, "w");
    if(file == NULL){
        return false;
    }
    fprintf(file, "page_id,tag_id\n");
    tagForEachRelation(journal->tags, takeInfoPageTag, file);
    fclose(file);
    return true;
}

//HELPER LOAD
bool loadWorkspace(Journal *journal, const char *path){
    FILE *file = fopen(path, "r");
    if(file == NULL){
        return false;
    }
    CharMachine machine;
    charMachineStart(&machine, file);
    charMachineAdv(&machine);
    
    CsvRecord record;
    if(csvRead(&machine, &record) != CSV_READ_OK){
        fclose(file);
        return false;
    }
    if(csvRead(&machine, &record) != CSV_READ_OK){
        fclose(file);
        return false;
    }
    if(record.count != 4){
        fclose(file);
        return false;
    }

    int version;
    if(!strParseInt(record.fields[0].text, &version) || version !=1){
        fclose(file);
        return false;
    }
    if(!strParseInt(record.fields[1].text, &journal->nextPageId)||
     !strParseInt(record.fields[2].text, &journal->nextBlockId) ||
     !strParseInt(record.fields[3].text,&journal->nextTagId )){
        fclose(file);
        return false;
     }
     fclose(file);
     return true;
}
 bool parseId(const char *text, char prefix, int *id){ //jg dipake buat parse block id. nanti ganti nama fungsi
    if(text[0]!= prefix){
        return false;
    }
    return strParseInt(text+1, id) && *id >=0;

}


bool parseBlockType(const char *text, BlockType *type){
    if(strEquals(text, "text")){
        *type  = BLOCK_TEXT;
        return true;
    }
    if(strEquals(text, "check")){
        *type = BLOCK_CHECK;
        return true;
    }
    return false;
}
bool loadPages(Journal *journal, const char *path){
    bool success = true;
    bool ulang = true;
    while(success && ulang){
        FILE *file = fopen(path, "r");
        if(file == NULL){
            return false;
        }
        CharMachine machine;
        charMachineStart(&machine, file);
        charMachineAdv(&machine);
    
        CsvRecord record;
        CsvReadStatus status = csvRead(&machine, &record);
        if(status != CSV_READ_OK || record.count != 3){
            success = false;
        }
        bool added = false;
        int pending = 0;
        if(success){
            status = csvRead(&machine, &record);
        }
        while(success && status == CSV_READ_OK){
            int pageId;
            int parentId;
            if(record.count != 3 || !parseId(record.fields[0].text,'P', &pageId)|| !parseId(record.fields[1].text, 'P', &parentId) || pageId == 0){
                success = false;
            }
            else if(!pageExists(journal->pages, pageId)){
                if(parentId==0 || pageExists(journal->pages, parentId)){
                    if(pageAdd(journal->pages, pageId, parentId, record.fields[2].text)!= STATUS_OK){
                        success = false;
                    }
                    else{
                        added = true;
                    }
                }
                else{
                    pending ++;
                }
            }
            if(success){
                status = csvRead(&machine, &record);
            }
        }
        if(status == CSV_READ_ERROR){
            success = false;
        }
        if(success && pending > 0 && !added){
            success = false;
        }
        fclose(file);
        ulang = pending  > 0;  
    } 
    return success;
}

bool loadBlocks(Journal *journal, const char *path){
    bool success = true;
    bool ulang = true;
    while(success && ulang){
        FILE *file = fopen(path, "r");
        if(file == NULL){
            return false;
        }
        CharMachine machine;
        charMachineStart(&machine, file);
        charMachineAdv(&machine);
    
        CsvRecord record;
        CsvReadStatus status = csvRead(&machine, &record);
        if(status!= CSV_READ_OK || record.count != 6){
            success = false;
        }
        bool added = false;
        int pending = 0;
        if(success){
            status = csvRead(&machine, &record);
        }
        while(success && status == CSV_READ_OK){
            int blockId, pageId, position, checkVal;
            BlockType type;
            if(!parseId(record.fields[0].text, 'B', &blockId)||
            !parseId(record.fields[1].text, 'P', &pageId)||
            !strParseInt(record.fields[2].text, &position)||
            !parseBlockType(record.fields[3].text, &type)||
            !strParseInt(record.fields[5].text, &checkVal)){
                success = false;
            }
            else if(blockId<1 || pageId<1 || position<1|| checkVal < 0 || checkVal > 1 ||!pageExists(journal->pages, pageId)){
                success = false;
            }
            else if (blockFind(journal->blocks, blockId) == NULL){
                int nextPosition = blockCountInPage(journal->blocks, pageId) + 1;
            
                if(position == nextPosition){
                    if(blockInsert(journal->blocks, blockId, pageId, position, type, record.fields[4].text, checkVal == 1)!= STATUS_OK){
                        success = false;
                    }
                    else{
                        added = true;
                    }
                }
                else if(position > nextPosition){
                    pending ++;
                }
                else{
                    success = false;
                }
            }
            if(success){
                status = csvRead(&machine, &record);
            }
        }
        if (status == CSV_READ_ERROR){
            success = false;
        }
        if (success && pending > 0 &&!added){
            success = false;
        }
        ulang = pending > 0;
        fclose(file);
    }
    return success;
}

bool loadLinks(Journal *journal, const char *path){
        FILE *file = fopen(path, "r");
        if(file == NULL){
            return false;
        }
        CharMachine machine;
        charMachineStart(&machine, file);
        charMachineAdv(&machine);
    
        CsvRecord record;
        CsvReadStatus status = csvRead(&machine, &record);
        bool success = status == CSV_READ_OK && record.count == 2;
        if(success){
            status = csvRead(&machine, &record);
        }
        while(success && status == CSV_READ_OK){
            int sourceId, targetId;
            if (record.count != 2 || !parseId(record.fields[0].text, 'P', &sourceId) || !parseId(record.fields[1].text, 'P', &targetId)) {
                success = false;
            }
            else if(!pageExists(journal->pages, sourceId) || !pageExists(journal->pages, targetId)){
                success = false;
            }
            else{
                if(linkAdd(journal->links, sourceId, targetId)!= STATUS_OK){
                    success = false;
                }
            }
            if(success){
                status = csvRead(&machine, &record);
            }
        }
        if(status == CSV_READ_ERROR){
            success = false;
        }
        fclose(file);
        return success;
}

bool loadTags(Journal *journal, const char *path){
    FILE *file = fopen(path, "r");
    if(file == NULL){
        return false;
    }
    CharMachine machine;
    charMachineStart(&machine, file);
    charMachineAdv(&machine);
    
    CsvRecord record;
    CsvReadStatus status = csvRead(&machine, &record);
    bool success = status == CSV_READ_OK && record.count == 2;
    if(success){
            status = csvRead(&machine, &record);
    }
    while(success && status == CSV_READ_OK){
        int tagId;
        if (record.count != 2 || !parseId(record.fields[0].text, 'T', &tagId) || tagId < 1) {
            success = false;
        }
        else if(tagCreate(journal->tags, tagId, record.fields[1].text) != STATUS_OK){
            success = false;
        }
        if(success){
            status = csvRead(&machine, &record);
        }
    }
    if(status == CSV_READ_ERROR){
        success = false;
    }
    fclose(file);
    return success;
}

bool loadPageTags(Journal *journal, const char *path){
    FILE *file = fopen(path, "r");
    if(file == NULL){
            return false;
    }
    CharMachine machine;
    charMachineStart(&machine, file);
    charMachineAdv(&machine);
    
    CsvRecord record;
    CsvReadStatus status = csvRead(&machine, &record);
    bool success = status == CSV_READ_OK && record.count == 2 && strEquals(record.fields[0].text, "page_id") && strEquals(record.fields[1].text, "tag_id");
    if(success){
            status = csvRead(&machine, &record);
    }
    while(success && status == CSV_READ_OK){
        int pageId, tagId;
        if (record.count != 2 || !parseId(record.fields[0].text, 'P', &pageId) || !parseId(record.fields[1].text, 'T', &tagId)) {
            success = false;
        }
        else if(!pageExists(journal->pages, pageId)){
            success = false;
        }
        else{
            if(tagAttach(journal->tags, pageId, tagId)!= STATUS_OK){
                success = false;
            }
        }
        if(success){
            status = csvRead(&machine, &record);
        }
    }
    if(status == CSV_READ_ERROR){
        success = false;
    }
    fclose(file);
    return success;
}


bool storageLoad(const char *folder, Journal *out, char error[STORAGE_ERROR_SIZE]) {
    // TODO: baca keenam CSV lewat io/csv. Kalau ada yang tidak valid, destroy jurnal sementara
    // dan isi error, misalnya "parent P9 pada pages.csv tidak ditemukan."
    // - workspace.csv: tepat satu baris, counter lebih besar dari semua ID yang ada
    // - pages.csv: urutan baris bebas, sisipkan berulang sampai semua parent tersedia;
    //   kalau tidak ada kemajuan berarti parent tidak ada atau ada siklus
    // - blocks.csv: kelompokkan per halaman, sisipkan urut posisi, posisi harus 1..n
    // - links.csv, tags.csv, page_tags.csv: halaman dan tag yang dirujuk harus ada
    struct stat info;
    char path[512];
    bool success = true;
    if (stat(folder, &info) != 0 || !S_ISDIR(info.st_mode)) {
        strCopy(error, STORAGE_ERROR_SIZE, "Folder tidak ditemukan.");
        return false;
    }
    if (journalInit(out) != STATUS_OK) {
        strCopy(error, STORAGE_ERROR_SIZE, "Memori tidak cukup.");
        return false;
    }
    int n = snprintf(path, sizeof(path), "%s/workspace.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;
    }
    if(!loadWorkspace(out, path)){
        strCopy(error, STORAGE_ERROR_SIZE,"Gagal membaca workspace.csv\n");
        success = false;
    }
    if(success){
        n = snprintf(path, sizeof(path), "%s/pages.csv", folder);
        if(n<0||(size_t)n >= sizeof(path)){
            strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
            return false;
        }
        if(!loadPages(out, path)){
            strCopy(error, STORAGE_ERROR_SIZE,"Gagal membaca pages.csv\n");
            success = false;
        }
    }
    if(success){
        n = snprintf(path, sizeof(path), "%s/blocks.csv", folder);
        if(n<0||(size_t)n >= sizeof(path)){
            strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
            return false;
        }
        if(!loadBlocks(out, path)){
            strCopy(error, STORAGE_ERROR_SIZE,"Gagal membaca blocks.csv\n");
            success = false;
        }
    }
    if(success){
        n = snprintf(path, sizeof(path), "%s/links.csv", folder);
        if(n<0||(size_t)n >= sizeof(path)){
            strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
            return false;
        }
        if(!loadLinks(out, path)){
            strCopy(error, STORAGE_ERROR_SIZE,"Gagal membaca links.csv\n");
            success = false;
        }
    }
    if(success){
        n = snprintf(path, sizeof(path), "%s/tags.csv", folder);
        if(n<0||(size_t)n >= sizeof(path)){
            strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
            return false;
        }
        if(!loadTags(out, path)){
            strCopy(error, STORAGE_ERROR_SIZE,"Gagal membaca tags.csv\n");
            success = false;
        }
    }
    if(success){
        n = snprintf(path, sizeof(path), "%s/page_tags.csv", folder);
        if(n<0||(size_t)n >= sizeof(path)){
            strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
            return false;
        }
        if(!loadPageTags(out, path)){
            strCopy(error, STORAGE_ERROR_SIZE,"Gagal membaca page_tags.csv\n");
            success = false;
        }
    }
    if(!success){
        journalDestroy(out);
        return false;
    }
    out->dirty = false;
    return true;
}

bool storageSave(const Journal *journal, const char *folder, char error[STORAGE_ERROR_SIZE]) {
    struct stat info;
    char path[512];

    if(stat(folder, &info) == 0){
        if(!S_ISDIR(info.st_mode)){
            strCopy(error, STORAGE_ERROR_SIZE, "Path bukan folder");
            return false;
        }
    }
    else{
        printf("Folder belum tersedia. Membuat folder...\n");
        if(mkdir(folder, 0777)!= 0){
            strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuat folder.");
            return false;
        }
    } 
    
    int n = snprintf(path, sizeof(path), "%s/workspace.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    if (!saveWorkspace(journal, path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan workspace.csv");
        return false;
    }

    n = snprintf(path, sizeof(path), "%s/pages.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    if (!savePages(journal, path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan pages.csv");
        return false;
    }

    n = snprintf(path, sizeof(path), "%s/blocks.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    if (!saveBlocks(journal, path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan blocks.csv");
        return false;
    }

    n = snprintf(path, sizeof(path), "%s/links.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    if (!saveLink(journal, path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan links.csv");
        return false;
    }

    n = snprintf(path, sizeof(path), "%s/tags.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    if (!saveTag(journal, path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan tags.csv");
        return false;
    }

    n = snprintf(path, sizeof(path), "%s/page_tags.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    if (!saveRelation(journal, path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan page_tags.csv");
        return false;
    }
    return true;
}

bool storageLoadEncrypted(const char *folder, const char *key, Journal *out, char error[STORAGE_ERROR_SIZE]) {
    // TODO: sama seperti storageLoad untuk file *.csv.enc, dengan decoder dari io/cipher
    (void)folder;
    (void)key;
    (void)out;
    strCopy(error, STORAGE_ERROR_SIZE, "LOAD_ENCRYPTED belum diimplementasikan.");
    return false;
}

bool storageSaveEncrypted(const Journal *journal, const char *folder, const char *key,
                          char error[STORAGE_ERROR_SIZE]) {
    // TODO: tulis *.csv.enc di folder terpisah, kunci tidak ikut disimpan
    (void)journal;
    (void)folder;
    (void)key;
    strCopy(error, STORAGE_ERROR_SIZE, "SAVE_ENCRYPTED belum diimplementasikan.");
    return false;
}
