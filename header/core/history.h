#ifndef CORE_HISTORY_H
#define CORE_HISTORY_H

typedef struct History History;

History *historyCreate(void);
void historyDestroy(History *history);
void historyClear(History *history);

#endif
