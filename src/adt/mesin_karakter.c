#include "adt/mesin_karakter.h"

#include <stddef.h>

void charMachineStart(CharMachine *machine, FILE *source) {
    machine->source = source;
    machine->current = '\0';
    machine->eof = false;
    machine->decoder = NULL;
    machine->decoderContext = NULL;
}

void charMachineSetDecoder(CharMachine *machine, CharDecoder decoder, void *context) {
    machine->decoder = decoder;
    machine->decoderContext = context;
}

void charMachineAdv(CharMachine *machine) {
    while (!machine->eof) {
        int next = fgetc(machine->source);
        if (next == EOF) {
            machine->eof = true;
            machine->current = '\0';
            return;
        }

        char c = (char)next;
        if (machine->decoder != NULL) {
            c = machine->decoder(c, machine->decoderContext);
        }
        if (c != '\r') {
            machine->current = c;
            return;
        }
    }
}
