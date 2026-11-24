
#include "io/csv.h"
#include "io/input.h"

CsvReadStatus csvRead(CharMachine *machine, CsvRecord *record){
    if(machine->eof){
        return CSV_READ_EOF;
    }
    if(machine->current == '\n'){
        while(!machine->eof && machine->current == '\n'){
            charMachineAdv(machine);
        }
        return machine->eof ? CSV_READ_EOF : CSV_READ_ERROR;
    }
    record->count = 1;
    for(int i =0; i<CSV_MAX_FIELDS; i++){
        wordClear(&record->fields[i]);
        record->quoted[i] = false;
    }
    int field = 0;
    bool petik1 = false;
    bool petik2 = false;
    bool mulai = false;
    bool done = false;
    while(!machine->eof && !done){
        char c = machine->current;
        if(petik1){
            if(c == '"'){
                charMachineAdv(machine);
                if(!machine->eof && machine->current == '"'){ //utk kasus ky ""Portal timur""
                    wordAppend(&record->fields[field], '"');
                    charMachineAdv(machine);
                }
                else{
                    petik1 = false;
                    petik2 = true;
                }

            }
            else if(c == '\n'){
                return CSV_READ_ERROR; // field teks hanya boleh satu baris
            }
            else{
                wordAppend(&record->fields[field], c);
                charMachineAdv(machine);
            }
        }
        else{
            if(c=='\n'){
                charMachineAdv(machine);
                done = true; // 1 baris udh terbaca
            }
            else if (c==','){
                field ++;
                if(field >= CSV_MAX_FIELDS){
                    return CSV_READ_ERROR;
                }
                record->count++;
                mulai = false;
                petik2 = false;
                charMachineAdv(machine);
            }
            else if (c=='"' && !mulai && !petik2){
                petik1 = true;
                mulai = true;
                record->quoted[field] = true;
                charMachineAdv(machine);
            }
            else{
                if(petik2 || c == '"'){
                    return CSV_READ_ERROR;
                }
                wordAppend(&record->fields[field], c);
                mulai = true;
                charMachineAdv(machine);
            }
        }
        if(record->fields[field].overflow || record->fields[field].length > TEXT_MAX_LENGTH){
            return CSV_READ_ERROR;
        }
    }
    if(petik1){
        return CSV_READ_ERROR;
    }
    return CSV_READ_OK;
}


bool csvWriterPutByte(CsvWriter *writer, unsigned char data){
    if(writer->cipher != NULL){
        data = cipherXor(writer->cipher, data);
    }
    return fputc(data, writer->file) != EOF;
}

bool csvWriterWriteText(CsvWriter *writer, const char *text){
    for(int i =0; text[i] != '\0'; i++){
        if(!csvWriterPutByte(writer, (unsigned char)text[i])){
            return false;
        }
    }
    return true;
}

bool csvWriterWriteInt(CsvWriter *writer, int value){
    char buffer[32];
    int length = snprintf(buffer, sizeof(buffer), "%d", value);
    if(length < 0 || length >= (int)sizeof(buffer)){
        return false;
    }
    return csvWriterWriteText(writer, buffer);
}
bool csvWriterWriteField(CsvWriter *writer, const char *text){
    if(!csvWriterPutByte(writer, '"')){
        return false;
    }
    for(int i =0; text[i]!= '\0'; i++){
        if(text[i] == '"'){
            if(!csvWriterPutByte(writer, '"')){
                return false;
            }
        }
        if(!csvWriterPutByte(writer, (unsigned char)text[i])){
            return false;
        }
    }
    return csvWriterPutByte(writer, '"');
}
