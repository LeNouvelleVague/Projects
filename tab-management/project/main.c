/* MARIN Alexandru-Andrei - 314CD */
#include "structsu.h"

#define MAX_LINE 50
#define MAX_PAGES 100
#define MAX_DESCRIPTION 1024

int main() {

    FILE *input = fopen("tema1.in", "r");
    //FILE *input = fopen("./tests/input/25.Backward_NoPages_Basic_Error.in", "r");
    FILE *output = fopen("tema1.out", "w");
    
    if (input == NULL || output == NULL) {
        printf("Error opening files!\n");
        return 1;
    }
    int pageCount;
    fscanf(input, "%d\n", &pageCount);
    char buffer[MAX_LINE];
    int id;
    char url[50];
    char* description = calloc(1, MAX_DESCRIPTION);
    PageList* internet = INIT_INTERNET();
    List* browser = INIT_LIST(internet);
    for (int i = 0; i < pageCount; i++) {
        fgets(buffer, MAX_LINE, input);
        id = atoi(buffer);
        
        fgets(url, MAX_LINE, input);
        if (url[strlen(url) - 1] == '\n')
            url[strlen(url) - 1] = '\0';
        
        fgets(description, MAX_DESCRIPTION, input);
        if (description[strlen(description) - 1] == '\n')
            description[strlen(description) - 1] = '\0';
        internet = PUSH_INTERNET(internet, id, url, my_strdup(description));
    }
    free(description);
    
    int operationCount;
    fscanf(input, "%d\n", &operationCount);
    
    for (int i = 0; i < operationCount; i++) {
        fgets(buffer, MAX_LINE, input);
        buffer[strcspn(buffer, "\n")] = 0;
        
        char operation[MAX_LINE] = "";
        int pageId = -1;
        
        sscanf(buffer, "%s %d", operation, &pageId);
        if (strcmp(operation, "OPEN") == 0) {
            browser = OPEN(browser, pageId, output);
        } else if (strcmp(operation, "NEW_TAB") == 0) {
            browser = NEW_TAB(browser);
        } else if (strcmp(operation, "CLOSE") == 0) {
            browser = CLOSE(browser, output);
        } else if (strcmp(operation, "NEXT") == 0) {
            browser = NEXT(browser);
        } else if (strcmp(operation, "PREV") == 0) {
            browser = PREV(browser);
        } else if (strcmp(operation, "PAGE") == 0) {
            browser = PAGE(internet, browser, pageId, output);
        } else if (strcmp(operation, "BACKWARD") == 0) {
            browser = BACKWARD(browser, output);
        } else if (strcmp(operation, "FORWARD") == 0) {
            browser = FORWARD(browser, output);
        } else if (strcmp(operation, "PRINT") == 0) {
            //printf("%d\n", browser->current_tab->tab->id);
            PRINT(browser, output);
        } else if (strcmp(operation, "PRINT_HISTORY") == 0) {
            PRINT_HISTORY(browser, pageId, output);
        }
    }
    
    fclose(input);
    fclose(output);
    
    return 0;
}