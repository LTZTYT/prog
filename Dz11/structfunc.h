#ifndef str
#define str
#include <stdio.h>

struct rabochiy{
    char name[31];
    char chin[31];
    float value;
    float ctaj;
};

void setter(struct rabochiy *person);
void view(const struct rabochiy person);

#endif
