#include "io/storage.h"

#include <sys/stat.h>

#include "utils/str.h"
#include "core/page.h"
#include "core/tag.h"
#include "io/csv.h"
#include "core/block.h"
#include "core/link.h"
#include "io/cipher.h"

typedef struct {
    const PageStore *store;
    CsvWriter *writer;
} SavePageCtx;

//HELPER SAVE

bool saveWorkspace(const Journal *journal, CsvWriter *writer){
    return csvWriterWriteText(writer, "schema_version,next_page_id,next_block_id,next_tag_id\n") &&
    csvWriterWriteText(writer, "1,") &&
    csvWriterWriteInt(writer, journal->nextPageId) &&
    csvWriterWriteText(writer, ",") &&
    csvWriterWriteInt(writer, journal->nextBlockId) &&
    csvWriterWriteText(writer, ",") &&
    csvWriterWriteInt(writer, journal->nextTagId) &&
    csvWriterWriteText(writer, "\n"); 
}


void takeInfoPages(int pageId, int depth, void *context){
    SavePageCtx *data = (SavePageCtx *)context;
    (void)depth;
    const char *title = pageGetTitle(data->store, pageId);
    int parentId = pageGetParent(data->store, pageId);
    csvWriterWriteText(data->writer, "P");
    csvWriterWriteInt(data->writer, pageId);
    csvWriterWriteText(data->writer, ",P");
    csvWriterWriteInt(data->writer, parentId);
    csvWriterWriteText(data->writer, ",");
    csvWriterWriteField(data->writer, title);
    csvWriterWriteText(data->writer, "\n");
}

bool savePages(const Journal *journal, CsvWriter *writer){
    if(!csvWriterWriteText(writer, "page_id,parent_id,title\n")){
        return false;
    }
    SavePageCtx data = {journal->pages, writer};
    pageForEach(journal->pages, takeInfoPages, &data);
    return ferror(writer->file) == 0;
}

void takeInfoBlock(const Block *block, int position, void *context){
    CsvWriter *writer = (CsvWriter *)context;
    const char *type;
    if(block->type == BLOCK_TEXT){
        type = "TEXT";
    }
    else{
        type = "CHECK";
    }
    csvWriterWriteText(writer, "B");
    csvWriterWriteInt(writer, block->id);
    csvWriterWriteText(writer,",P");
    csvWriterWriteInt(writer, block->pageId);
    csvWriterWriteText(writer,",");
    csvWriterWriteInt(writer, position);
    csvWriterWriteText(writer, ",");
    csvWriterWriteText(writer, type);
    csvWriterWriteText(writer, ",");
    csvWriterWriteField(writer, block->text);
    csvWriterWriteText(writer, ",");
    csvWriterWriteInt(writer, block->checked ? 1 : 0);
    csvWriterWriteText(writer, "\n");
}

bool saveBlocks( const Journal *journal, CsvWriter *writer){
    if(!csvWriterWriteText(writer, "block_id,page_id,position,type,text,checked\n")){
        return false;
    }
    blockForEach(journal->blocks, takeInfoBlock, writer);
    return ferror(writer->file) == 0;
}

void takeInfoLink(int sourceId, int targetId, void *context){
    CsvWriter *writer = (CsvWriter *)context;
    csvWriterWriteText(writer, "P");
    csvWriterWriteInt(writer, sourceId);
    csvWriterWriteText(writer,",P");
    csvWriterWriteInt(writer, targetId);
    csvWriterWriteText(writer,"\n");
}
bool saveLink(const Journal *journal, CsvWriter *writer){
    if(!csvWriterWriteText(writer, "source_id,target_id\n")){
        return false;
    };
    linkForEach(journal->links, takeInfoLink, writer);
    return ferror(writer->file) == 0;
}

void takeInfoTag(int tagId, const char *name, void *context){
    CsvWriter *writer = (CsvWriter *)context;
    csvWriterWriteText(writer, "T");
    csvWriterWriteInt(writer, tagId);
    csvWriterWriteText(writer, ",");
    csvWriterWriteField(writer, name);
    csvWriterWriteText(writer,"\n");
}

bool saveTag(const Journal *journal, CsvWriter *writer){
    if(!csvWriterWriteText(writer, "tag_id,name\n")){
        return false;
    };
    tagForEach(journal->tags, takeInfoTag, writer);
    return ferror(writer->file) == 0;
}

void takeInfoPageTag(int pageId, int tagId, void *context){
    CsvWriter *writer = (CsvWriter *)context;
    csvWriterWriteText(writer, "P");
    csvWriterWriteInt(writer, pageId);
    csvWriterWriteText(writer,",T");
    csvWriterWriteInt(writer, tagId);
    csvWriterWriteText(writer,"\n");
}
bool saveRelation( const Journal *journal, CsvWriter *writer){
    if(!csvWriterWriteText(writer, "page_id,tag_id\n")){
        return false;
    };
    tagForEachRelation(journal->tags, takeInfoPageTag, writer);
    return ferror(writer->file) == 0;
}

//HELPER LOAD
typedef struct {
    FILE *file;
    CharMachine machine;
    CsvRecord record;
    int line;
    const char *name;
} CsvReader;

// Nama kolom harus sama persis dengan header, misalnya "page_id,parent_id,title"
static bool headerMatches(const CsvRecord *record, const char *header){
    int field = 0;
    int pos = 0;
    for(int i = 0; ; i++){
        char c = header[i];
        if(field >= record->count){
            return false;
        }
        if(c == ',' || c == '\0'){
            if(record->quoted[field] || record->fields[field].text[pos] != '\0'){
                return false;
            }
            field++;
            pos = 0;
            if(c == '\0'){
                return field == record->count;
            }
        }
        else{
            if(record->fields[field].text[pos] != c){
                return false;
            }
            pos++;
        }
    }
}

// BOM UTF-8 (EF BB BF) dari editor seperti Excel dilewati
static void skipBom(CharMachine *machine){
    const char bom[] = {(char)0xEF, (char)0xBB, (char)0xBF};
    for(int i = 0; i < 3 && !machine->eof && machine->current == bom[i]; i++){
        charMachineAdv(machine);
    }
}

static bool openCsv(CsvReader *reader, const char *path, const char *name, const char *header, XorCtx *ctx,
                    char *error){
    reader->name = name;
    reader->line = 1;
    reader->file = fopen(path, "r");
    if(reader->file == NULL){
        snprintf(error, STORAGE_ERROR_SIZE, "%s%s tidak ditemukan.", name, ctx != NULL ? ".enc" : "");
        return false;
    }
    charMachineStart(&reader->machine, reader->file);
    if(ctx != NULL){
        ctx->position = 0;
        charMachineSetDecoder(&reader->machine, decodeXor, ctx);
    }
    charMachineAdv(&reader->machine);
    skipBom(&reader->machine);
    if(csvRead(&reader->machine, &reader->record) != CSV_READ_OK || !headerMatches(&reader->record, header)){
        if(ctx!=NULL){
            snprintf(error, STORAGE_ERROR_SIZE, "kunci dekripsi salah atau %s.enc tidak valid.", name);
        }
        else{
            snprintf(error, STORAGE_ERROR_SIZE, "Format header %s tidak valid.", name);
        }
        fclose(reader->file);
        return false;
    }
    return true;
}

static CsvReadStatus nextRecord(CsvReader *reader){
    reader->line++;
    return csvRead(&reader->machine, &reader->record);
}

static bool invalidLine(const CsvReader *reader, char *error){
    snprintf(error, STORAGE_ERROR_SIZE, "baris %d pada %s tidak valid.", reader->line, reader->name);
    return false;
}

bool parseId(const char *text, char prefix, int *id){
    if(text[0]!= prefix){
        return false;
    }
    return strParseInt(text+1, id) && *id >=0;
}

bool parseBlockType(const char *text, BlockType *type){
    if(strEquals(text, "TEXT")){
        *type  = BLOCK_TEXT;
        return true;
    }
    if(strEquals(text, "CHECK")){
        *type = BLOCK_CHECK;
        return true;
    }
    return false;
}

bool loadWorkspace(Journal *journal, const char *path, XorCtx *ctx, char *error){
    CsvReader reader;
    if(!openCsv(&reader, path, "workspace.csv", "schema_version,next_page_id,next_block_id,next_tag_id", ctx,
                error)){
        return false;
    }

    bool success = false;
    int version;
    CsvRecord *record = &reader.record;
    if(nextRecord(&reader) != CSV_READ_OK || record->count != 4){
        snprintf(error, STORAGE_ERROR_SIZE, "workspace.csv harus berisi satu baris data dengan 4 kolom.");
    }
    else if(!strParseInt(record->fields[0].text, &version) || version != 1){
        snprintf(error, STORAGE_ERROR_SIZE, "schema_version pada workspace.csv harus 1.");
    }
    else if(!strParseInt(record->fields[1].text, &journal->nextPageId) || journal->nextPageId < 1 ||
            !strParseInt(record->fields[2].text, &journal->nextBlockId) || journal->nextBlockId < 1 ||
            !strParseInt(record->fields[3].text, &journal->nextTagId) || journal->nextTagId < 1){
        snprintf(error, STORAGE_ERROR_SIZE, "counter ID pada workspace.csv tidak valid.");
    }
    else if(nextRecord(&reader) != CSV_READ_EOF){
        snprintf(error, STORAGE_ERROR_SIZE, "workspace.csv harus berisi tepat satu baris data.");
    }
    else{
        success = true;
    }
    fclose(reader.file);
    return success;
}

// true kalau pageId muncul sebagai page_id di pages.csv
static bool pagesFileHasId(const char *path, int pageId, XorCtx *ctx){
    char ignored[STORAGE_ERROR_SIZE];
    CsvReader reader;
    if(!openCsv(&reader, path, "pages.csv", "page_id,parent_id,title", ctx, ignored)){
        return false;
    }
    bool found = false;
    int id;
    while(!found && nextRecord(&reader) == CSV_READ_OK){
        found = parseId(reader.record.fields[0].text, 'P', &id) && id == pageId;
    }
    fclose(reader.file);
    return found;
}

// Baris boleh berurutan acak, jadi file dibaca berulang sampai semua parent tersedia
bool loadPages(Journal *journal, const char *path, XorCtx *ctx, char *error){
    bool firstPass = true;
    while(true){
        CsvReader reader;
        if(!openCsv(&reader, path, "pages.csv", "page_id,parent_id,title", ctx, error)){
            return false;
        }

        bool success = true;
        bool added = false;
        int pending = 0;
        int stuckPage = 0;
        int stuckParent = 0;
        CsvReadStatus status;
        while(success && (status = nextRecord(&reader)) == CSV_READ_OK){
            CsvRecord *record = &reader.record;
            int pageId, parentId;
            if(record->count != 3 || !parseId(record->fields[0].text, 'P', &pageId) ||
               !parseId(record->fields[1].text, 'P', &parentId) || pageId == 0 || !record->quoted[2]){
                success = invalidLine(&reader, error);
            }
            else if(pageExists(journal->pages, pageId)){
                if(firstPass){
                    snprintf(error, STORAGE_ERROR_SIZE, "halaman P%d pada pages.csv ganda.", pageId);
                    success = false;
                }
            }
            else if(parentId == 0 || pageExists(journal->pages, parentId)){
                Status result = pageAdd(journal->pages, pageId, parentId, record->fields[2].text);
                if(result == STATUS_INVALID){
                    snprintf(error, STORAGE_ERROR_SIZE, "judul P%d pada pages.csv kosong.", pageId);
                    success = false;
                }
                else if(result != STATUS_OK){
                    success = invalidLine(&reader, error);
                }
                else{
                    added = true;
                }
            }
            else if(pending++ == 0){
                stuckPage = pageId;
                stuckParent = parentId;
            }
        }
        fclose(reader.file);

        if(success && status == CSV_READ_ERROR){
            success = invalidLine(&reader, error);
        }
        if(!success){
            return false;
        }
        if(pending == 0){
            return true;
        }
        if(!added){
            if(pagesFileHasId(path, stuckParent,ctx)){
                snprintf(error, STORAGE_ERROR_SIZE, "parent P%d dan P%d pada pages.csv membentuk siklus.",
                         stuckParent, stuckPage);
            }
            else{
                snprintf(error, STORAGE_ERROR_SIZE, "parent P%d pada pages.csv tidak ditemukan.", stuckParent);
            }
            return false;
        }
        firstPass = false;
    }
}

// Blok disisipkan urut posisi per halaman, jadi file dibaca berulang seperti pages.csv
bool loadBlocks(Journal *journal, const char *path, XorCtx *ctx, char *error){
    bool firstPass = true;
    while(true){
        CsvReader reader;
        if(!openCsv(&reader, path, "blocks.csv", "block_id,page_id,position,type,text,checked", ctx, error)){
            return false;
        }

        bool success = true;
        bool added = false;
        int pending = 0;
        int stuckPage = 0;
        CsvReadStatus status;
        while(success && (status = nextRecord(&reader)) == CSV_READ_OK){
            CsvRecord *record = &reader.record;
            int blockId, pageId, position, checkVal;
            BlockType type;
            if(record->count != 6 || !parseId(record->fields[0].text, 'B', &blockId) ||
               !parseId(record->fields[1].text, 'P', &pageId) || !strParseInt(record->fields[2].text, &position) ||
               !parseBlockType(record->fields[3].text, &type) || !strParseInt(record->fields[5].text, &checkVal) ||
               blockId < 1 || position < 1 || checkVal < 0 || checkVal > 1 || (type == BLOCK_TEXT && checkVal == 1) ||
               !record->quoted[4]){
                success = invalidLine(&reader, error);
            }
            else if(!pageExists(journal->pages, pageId)){
                snprintf(error, STORAGE_ERROR_SIZE, "halaman P%d pada blocks.csv tidak ditemukan.", pageId);
                success = false;
            }
            else if(blockFind(journal->blocks, blockId) != NULL){
                if(firstPass){
                    snprintf(error, STORAGE_ERROR_SIZE, "blok B%d pada blocks.csv ganda.", blockId);
                    success = false;
                }
            }
            else{
                int nextPosition = blockCountInPage(journal->blocks, pageId) + 1;
                if(position == nextPosition){
                    Status result = blockInsert(journal->blocks, blockId, pageId, position, type,
                                                record->fields[4].text, checkVal == 1);
                    if(result == STATUS_INVALID){
                        snprintf(error, STORAGE_ERROR_SIZE, "teks B%d pada blocks.csv kosong.", blockId);
                        success = false;
                    }
                    else if(result != STATUS_OK){
                        success = invalidLine(&reader, error);
                    }
                    else{
                        added = true;
                    }
                }
                else if(position > nextPosition){
                    if(pending++ == 0){
                        stuckPage = pageId;
                    }
                }
                else{
                    snprintf(error, STORAGE_ERROR_SIZE, "posisi blok P%d pada blocks.csv ganda.", pageId);
                    success = false;
                }
            }
        }
        fclose(reader.file);

        if(success && status == CSV_READ_ERROR){
            success = invalidLine(&reader, error);
        }
        if(!success){
            return false;
        }
        if(pending == 0){
            return true;
        }
        if(!added){
            snprintf(error, STORAGE_ERROR_SIZE, "posisi blok P%d pada blocks.csv tidak berurutan dari 1.", stuckPage);
            return false;
        }
        firstPass = false;
    }
}

bool loadLinks(Journal *journal, const char *path, XorCtx *ctx, char *error){
    CsvReader reader;
    if(!openCsv(&reader, path, "links.csv", "source_id,target_id", ctx, error)){
        return false;
    }

    bool success = true;
    CsvReadStatus status;
    while(success && (status = nextRecord(&reader)) == CSV_READ_OK){
        CsvRecord *record = &reader.record;
        int sourceId, targetId;
        if(record->count != 2 || !parseId(record->fields[0].text, 'P', &sourceId) ||
           !parseId(record->fields[1].text, 'P', &targetId)){
            success = invalidLine(&reader, error);
        }
        else if(!pageExists(journal->pages, sourceId) || !pageExists(journal->pages, targetId)){
            int missing = pageExists(journal->pages, sourceId) ? targetId : sourceId;
            snprintf(error, STORAGE_ERROR_SIZE, "halaman P%d pada links.csv tidak ditemukan.", missing);
            success = false;
        }
        else{
            Status result = linkAdd(journal->links, sourceId, targetId);
            if(result == STATUS_DUPLICATE){
                snprintf(error, STORAGE_ERROR_SIZE, "link P%d ke P%d pada links.csv ganda.", sourceId, targetId);
                success = false;
            }
            else if(result == STATUS_NOT_ALLOWED){
                snprintf(error, STORAGE_ERROR_SIZE, "link P%d ke dirinya sendiri pada links.csv.", sourceId);
                success = false;
            }
            else if(result != STATUS_OK){
                success = invalidLine(&reader, error);
            }
        }
    }
    fclose(reader.file);

    if(success && status == CSV_READ_ERROR){
        success = invalidLine(&reader, error);
    }
    return success;
}

bool loadTags(Journal *journal, const char *path, XorCtx *ctx, char *error){
    CsvReader reader;
    if(!openCsv(&reader, path, "tags.csv", "tag_id,name", ctx, error)){
        return false;
    }

    bool success = true;
    CsvReadStatus status;
    while(success && (status = nextRecord(&reader)) == CSV_READ_OK){
        CsvRecord *record = &reader.record;
        int tagId;
        if(record->count != 2 || !parseId(record->fields[0].text, 'T', &tagId) || tagId < 1 || !record->quoted[1]){
            success = invalidLine(&reader, error);
        }
        else{
            Status result = tagCreate(journal->tags, tagId, record->fields[1].text);
            if(result == STATUS_DUPLICATE && tagGetName(journal->tags, tagId) != NULL){
                snprintf(error, STORAGE_ERROR_SIZE, "tag T%d pada tags.csv ganda.", tagId);
                success = false;
            }
            else if(result == STATUS_DUPLICATE){
                snprintf(error, STORAGE_ERROR_SIZE, "nama tag T%d pada tags.csv sudah dipakai tag lain.", tagId);
                success = false;
            }
            else if(result != STATUS_OK){
                snprintf(error, STORAGE_ERROR_SIZE, "nama tag T%d pada tags.csv tidak valid.", tagId);
                success = false;
            }
        }
    }
    fclose(reader.file);

    if(success && status == CSV_READ_ERROR){
        success = invalidLine(&reader, error);
    }
    return success;
}

bool loadPageTags(Journal *journal, const char *path, XorCtx *ctx, char *error){
    CsvReader reader;
    if(!openCsv(&reader, path, "page_tags.csv", "page_id,tag_id", ctx, error)){
        return false;
    }

    bool success = true;
    CsvReadStatus status;
    while(success && (status = nextRecord(&reader)) == CSV_READ_OK){
        CsvRecord *record = &reader.record;
        int pageId, tagId;
        if(record->count != 2 || !parseId(record->fields[0].text, 'P', &pageId) ||
           !parseId(record->fields[1].text, 'T', &tagId)){
            success = invalidLine(&reader, error);
        }
        else if(!pageExists(journal->pages, pageId)){
            snprintf(error, STORAGE_ERROR_SIZE, "halaman P%d pada page_tags.csv tidak ditemukan.", pageId);
            success = false;
        }
        else{
            Status result = tagAttach(journal->tags, pageId, tagId);
            if(result == STATUS_NOT_FOUND){
                snprintf(error, STORAGE_ERROR_SIZE, "tag T%d pada page_tags.csv tidak ditemukan.", tagId);
                success = false;
            }
            else if(result == STATUS_DUPLICATE){
                snprintf(error, STORAGE_ERROR_SIZE, "pasangan P%d dan T%d pada page_tags.csv ganda.", pageId, tagId);
                success = false;
            }
            else if(result != STATUS_OK){
                success = invalidLine(&reader, error);
            }
        }
    }
    fclose(reader.file);

    if(success && status == CSV_READ_ERROR){
        success = invalidLine(&reader, error);
    }
    return success;
}

static void maxPageId(int pageId, int depth, void *context){
    (void)depth;
    int *max = context;
    if(pageId > *max){
        *max = pageId;
    }
}

static void maxBlockId(const Block *block, int position, void *context){
    (void)position;
    int *max = context;
    if(block->id > *max){
        *max = block->id;
    }
}

static void maxTagId(int tagId, const char *name, void *context){
    (void)name;
    int *max = context;
    if(tagId > *max){
        *max = tagId;
    }
}

// Counter harus lebih besar dari semua ID yang sudah dipakai
static bool checkCounters(const Journal *journal, char *error){
    int maxPage = 0, maxBlock = 0, maxTag = 0;
    pageForEach(journal->pages, maxPageId, &maxPage);
    blockForEach(journal->blocks, maxBlockId, &maxBlock);
    tagForEach(journal->tags, maxTagId, &maxTag);

    if(journal->nextPageId <= maxPage){
        snprintf(error, STORAGE_ERROR_SIZE, "next_page_id pada workspace.csv harus lebih besar dari %d.", maxPage);
        return false;
    }
    if(journal->nextBlockId <= maxBlock){
        snprintf(error, STORAGE_ERROR_SIZE, "next_block_id pada workspace.csv harus lebih besar dari %d.", maxBlock);
        return false;
    }
    if(journal->nextTagId <= maxTag){
        snprintf(error, STORAGE_ERROR_SIZE, "next_tag_id pada workspace.csv harus lebih besar dari %d.", maxTag);
        return false;
    }
    return true;
}

typedef bool (*CsvLoader)(Journal *journal, const char *path, XorCtx *ctx, char *error);

bool storageLoad(const char *folder, Journal *out, char error[STORAGE_ERROR_SIZE]) {
    static const char *const FILES[] = {"workspace.csv", "pages.csv", "blocks.csv", "links.csv", "tags.csv",
                                        "page_tags.csv"};
    static const CsvLoader LOADERS[] = {loadWorkspace, loadPages, loadBlocks, loadLinks, loadTags, loadPageTags};

    struct stat info;
    if (stat(folder, &info) != 0 || !S_ISDIR(info.st_mode)) {
        strCopy(error, STORAGE_ERROR_SIZE, "folder tidak ditemukan.");
        return false;
    }
    if (journalInit(out) != STATUS_OK) {
        strCopy(error, STORAGE_ERROR_SIZE, "memori tidak cukup.");
        return false;
    }

    bool success = true;
    for (size_t i = 0; success && i < sizeof(FILES) / sizeof(FILES[0]); i++) {
        char path[512];
        int n = snprintf(path, sizeof(path), "%s/%s", folder, FILES[i]);
        if (n < 0 || (size_t)n >= sizeof(path)) {
            strCopy(error, STORAGE_ERROR_SIZE, "path folder terlalu panjang.");
            success = false;
        } else {
            success = LOADERS[i](out, path, NULL, error);
        }
    }
    if (success) {
        success = checkCounters(out, error);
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

    int n = snprintf(path, sizeof(path), "%s/workspace.csv.enc", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;
    }
    if(stat(path, &info) == 0){
        strCopy(error, STORAGE_ERROR_SIZE, "Folder berisi konfigurasi terenkripsi. Gunakan folder lain.");
        return false;
    }

    n = snprintf(path, sizeof(path), "%s/workspace.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    FILE *file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka workspace.csv");
        return false;
    }
    CsvWriter writer = {file, NULL};
    if (!saveWorkspace(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan workspace.csv");
        return false;
    }
    fclose(file);

    n = snprintf(path, sizeof(path), "%s/pages.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka pages.csv");
        return false;
    }
    writer.file = file;
    if (!savePages(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan pages.csv");
        return false;
    }
    fclose(file);

    n = snprintf(path, sizeof(path), "%s/blocks.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka blocks.csv");
        return false;
    }
    writer.file = file;
    if (!saveBlocks(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan blocks.csv");
        return false;
    }
    fclose(file);

    n = snprintf(path, sizeof(path), "%s/links.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka links.csv");
        return false;
    }
    writer.file = file;
    if (!saveLink(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan links.csv");
        return false;
    }
    fclose(file);
    n = snprintf(path, sizeof(path), "%s/tags.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka tags.csv");
        return false;
    }
    writer.file = file;
    if (!saveTag(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan tags.csv");
        return false;
    }
    fclose(file);

    n = snprintf(path, sizeof(path), "%s/page_tags.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;

    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka page_tags.csv");
        return false;
    }
    writer.file = file;
    if (!saveRelation(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan page_tags.csv");
        return false;
    }
    fclose(file);
    return true;
}

bool storageLoadEncrypted(const char *folder, const char *key, Journal *out, char error[STORAGE_ERROR_SIZE]) {
    static const char *const FILES[] = {"workspace.csv.enc", "pages.csv.enc", "blocks.csv.enc", "links.csv.enc", "tags.csv.enc",
                                        "page_tags.csv.enc"};
    static const CsvLoader LOADERS[] = {loadWorkspace, loadPages, loadBlocks, loadLinks, loadTags, loadPageTags};

    struct stat info;
    if (stat(folder, &info) != 0 || !S_ISDIR(info.st_mode)) {
        strCopy(error, STORAGE_ERROR_SIZE, "folder tidak ditemukan.");
        return false;
    }
    if (journalInit(out) != STATUS_OK) {
        strCopy(error, STORAGE_ERROR_SIZE, "memori tidak cukup.");
        return false;
    }
    XorCtx ctx = {.key = key, .keyLength = strLength(key), .position = 0};
    bool success = true;
    for (size_t i = 0; success && i < sizeof(FILES) / sizeof(FILES[0]); i++) {
        char path[512];
        int n = snprintf(path, sizeof(path), "%s/%s", folder, FILES[i]);
        if (n < 0 || (size_t)n >= sizeof(path)) {
            strCopy(error, STORAGE_ERROR_SIZE, "path folder terlalu panjang.");
            success = false;
        } else {
            success = LOADERS[i](out, path, &ctx, error);
        }
    }
    if (success) {
        success = checkCounters(out, error);
    }

    if(!success){
        journalDestroy(out);
        return false;
    }
    out->dirty = false;
    return true;
}

bool storageSaveEncrypted(const Journal *journal, const char *folder, const char *key,
                          char error[STORAGE_ERROR_SIZE]) {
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
    //cek folder konfig apa bukan
    int n = snprintf(path, sizeof(path), "%s/workspace.csv", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;
    }
    if(stat(path, &info) == 0){
        strCopy(error, STORAGE_ERROR_SIZE, "Folder berisi konfigurasi biasa. Gunakan folder lain.");
        return false;
    }

    n = snprintf(path, sizeof(path), "%s/workspace.csv.enc", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;
    }
    XorCtx ctx = {.key = key, .keyLength = strLength(key), .position = 0};
    FILE *file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka workspace.csv.enc");
        return false;
    }
    CsvWriter writer = {file, &ctx};
    if(!saveWorkspace(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan workspace.csv.enc");
        return false;
   }
    fclose(file);
    ctx.position = 0;

    n = snprintf(path, sizeof(path), "%s/pages.csv.enc", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;
    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka pages.csv.enc");
        return false;
    }
    writer.file = file;
    if(!savePages(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan pages.csv.enc");
        return false;
   }
    fclose(file);
    ctx.position = 0;


    n = snprintf(path, sizeof(path), "%s/blocks.csv.enc", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;
    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka blocks.csv.enc");
        return false;
    }
    writer.file = file;
    if(!saveBlocks(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan blocks.csv.enc");
        return false;
   }
   fclose(file);
   ctx.position = 0;

   n = snprintf(path, sizeof(path), "%s/links.csv.enc", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;
    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka links.csv.enc");
        return false;
    }
    writer.file = file;
    if(!saveLink(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan links.csv.enc");
        return false;
   }
    fclose(file);
    ctx.position = 0;

    n = snprintf(path, sizeof(path), "%s/tags.csv.enc", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;
    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka tags.csv.enc");
        return false;
    }
    writer.file = file;
    if(!saveTag(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan tags.csv.enc");
        return false;
   }
   fclose(file);
   ctx.position = 0;

   n = snprintf(path, sizeof(path), "%s/page_tags.csv.enc", folder);
    if(n<0||(size_t)n >= sizeof(path)){
        strCopy(error, STORAGE_ERROR_SIZE, "Path terlalu panjang.");
        return false;
    }
    file = fopen(path, "wb");
    if(file == NULL){
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal membuka page_tags.csv.enc");
        return false;
    }
    writer.file = file;
    if(!saveRelation(journal, &writer)){
        fclose(file);
        strCopy(error, STORAGE_ERROR_SIZE, "Gagal menyimpan page_tags.csv.enc");
        return false;
   }
   fclose(file);
   ctx.position = 0;
   return true;
}
