#define C_UTILS_GETLINE_IMPLEMENTATION
#include "c_utils_getline.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    if (getline_init() == -1)
        return 1;

    getline_t *g = getline_new();

    /*You can remove the comment of the line below to test non-echoing input*/
    // getline_make_invisible(g);

    while (getline_prompt(g, "> ") >= 0) {
        if (strcmp(g->data, "q") == 0)
            break;
        printf("%s\n", g->data);
    }

    getline_delete(g);
    getline_close();
    return 0;
}
