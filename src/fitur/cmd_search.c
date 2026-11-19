// BELUM DIIMPLEMENTASIKAN: skeleton. Wajib diisi PIC WP6 (Samantha).
#include "fitur/cmd_search.h"
#include "utils/str.h" 
#include "io/input.h"
#include "core/page.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    const PageStore *store;
    const char *keyword;
    int found;
} SearchCtx;

static void processPage(int pageId, int depth, void *context){
    SearchCtx *data = (SearchCtx *)context;
    (void)depth;
    const char *title = pageGetTitle((data->store), pageId);
    int parentId = pageGetParent(data->store, pageId);
    if(title != NULL){
         if(strContainsIgnoreCase(title, data->keyword)){
            data->found ++;
            printf("[P%d] %s (parent P%d)\n", pageId, title, parentId);
         }
    }
    
}

CommandResult cmdSearch(Journal *journal) {
    Word input;
    InputStatus status = inputReadText("Masukkan kata pencarian: ", &input);
    if(status == INPUT_OK){
        SearchCtx data = {journal->pages, input.text, 0};
        pageForEach(journal->pages, processPage, &data);
        if(data.found == 0){
            printf("Halaman tidak ditemukan\n");
        }
    }
    else{
        printf("%s\n", inputStatusMessage(status));
    }
    return COMMAND_NO_CHANGE;
}

typedef struct{
    int *ids;
    int count;
} CollectCtx;

static void collectPages(int pageId, int depth, void *context){
    CollectCtx *data =  (CollectCtx *)context;
    (void) depth;
    data->ids[data->count] = pageId;
    data->count++;
}

static void sortPages(int *ids, int count, const PageStore *store, bool sortByTitle, bool descending){
    for(int i = 0; i<count-1; i++){
        int now = i;
        for(int j = i+1; j<count; j++){
            int compare;
            if(sortByTitle){
                const char *titleNow = pageGetTitle(store, ids[now]);
                const char *titleCheck = pageGetTitle(store, ids[j]);
                compare = strCompareIgnoreCase(titleCheck, titleNow);
                if(compare==0){
                    if(ids[j] < ids[now]){
                        now = j;
                    }    
                }
                else{
                    if(!descending){
                        if(compare < 0){
                            now = j;
                        }
                    }
                    else{
                        if(compare > 0){
                            now = j;
                        }
                    }
                }
            }
            else{
                if(!descending){
                    if(ids[j] < ids[now]){
                        now = j;
                    }
                }
                else{
                    if(ids[j] > ids[now]){
                        now = j;
                    }
                }
            }
        }
        int temp = ids[i];
        ids[i] = ids[now];
        ids[now] = temp;
    }
}

CommandResult cmdPages(Journal *journal) {
    Word inputTipe;
    InputStatus status = inputReadText("Urutkan berdasarkan (ID/TITLE): ", &inputTipe);
    if(status == INPUT_OK){
        if(!strEqualsIgnoreCase(inputTipe.text, "ID") && !strEqualsIgnoreCase(inputTipe.text, "TITLE")){
            status = INPUT_INVALID;
        }
    }
    if (status == INPUT_OK){
        Word inputArah;
        InputStatus status = inputReadText("Urutan (ASC/DESC): ", &inputArah);
        if(status == INPUT_OK){
            if(!strEqualsIgnoreCase(inputArah.text, "ASC") && !strEqualsIgnoreCase(inputArah.text, "DESC")){
                status = INPUT_INVALID;
            }
        }
        if (status==INPUT_OK){
            int count = pageStoreCount(journal->pages);
            if (count == 0){
                printf("Belum ada halaman.\n");
                return COMMAND_NO_CHANGE;
            }
            int *ids = malloc(count * sizeof(int));
            if(ids == NULL){
                printf("Gagal mengalokasikan memori.\n");
                return COMMAND_NO_CHANGE;
            }
            CollectCtx data = {ids, 0};
            pageForEach(journal->pages, collectPages, &data);
            if(strEqualsIgnoreCase(inputArah.text, "ASC") && strEqualsIgnoreCase(inputTipe.text, "TITLE")){
                sortPages(data.ids, data.count, journal->pages, true , false);
            }
            else if(strEqualsIgnoreCase(inputArah.text, "ASC")  &&strEqualsIgnoreCase(inputTipe.text, "ID")){
                sortPages(data.ids, data.count, journal->pages, false , false);
            }
            else if(strEqualsIgnoreCase(inputArah.text, "DESC")  && strEqualsIgnoreCase(inputTipe.text, "TITLE")){
                sortPages(data.ids, data.count, journal->pages, true , true);
            }
            else if(strEqualsIgnoreCase(inputArah.text, "DESC")  &&strEqualsIgnoreCase(inputTipe.text, "ID")){
                sortPages(data.ids, data.count, journal->pages, false , true);

            }
            for(int i =0; i < data.count ; i++){
                int pageId = ids[i];
                const char *title = pageGetTitle(journal->pages, pageId);
                int parentId  = pageGetParent(journal->pages, pageId);
                printf("[P%d] %s (parent P%d)\n", pageId, title, parentId);
            }
            free(ids);
        }
        else{
            printf("%s\n", inputStatusMessage(status));
        }

    }
    else{
        printf("%s\n", inputStatusMessage(status));
    }
    return COMMAND_NO_CHANGE;
}

