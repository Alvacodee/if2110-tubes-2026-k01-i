#ifndef CORE_LINK_H
#define CORE_LINK_H

typedef struct LinkGraph LinkGraph;

LinkGraph *linkGraphCreate(void);
void linkGraphDestroy(LinkGraph *graph);

#endif
