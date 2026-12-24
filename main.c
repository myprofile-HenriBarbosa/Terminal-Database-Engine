#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include "database.h"
#include "utils.h"


int main(void) {
    printf("========== C DATABASE ENGINE ==========\n");

    
    char input[256];
    Database db = {NULL, 0, 2, 0};

    char *listCmds[] = {
        "insert",
        "delete",
        "listcmds",
        "replaceScore",
        "list",
        "stats",
        "destroy",
        "exit"
    };

    while (1) {
        printf("Type a command:\n");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        char *cmd = strtok(input, " \n");
        if (cmd == NULL) continue;

        if (strcmp(cmd, "insert") == 0) {
            char *name = strtok(NULL, " \n");
            char *score = strtok(NULL, " \n");

            if (name == NULL || score == NULL) {
                printf("Needs argument (name) and (score) for insert command\n");
                continue;
            }

            if (isdigit((unsigned char)name[0])) {
                printf("First letter of argument (name) can't contain a digit\n");
            }
            else {
                int parsedScore;

                if (!parseInt(score, &parsedScore)) {
                    printf("Invalid third argument (score)\n");
                    continue;
                }

                DBResult code = db_insert(&db, name, parsedScore);

                if (code == DB_SUCCESS)
                    printf("Successfully inserted record of %s\n", name);
                else if (code == DB_ERR_NAME_LENGTH) {
                    printf("(name) argument must not surpass limit of 19 characters\n");
                    continue;
                }
                else if (code == DB_ERR_DUPLICATE) {
                    printf("Record of %s already exists, error: Duplicate\n", name);
                    continue;
                }
                else if (code == DB_FAILURE) {
                    printf("Failed to allocate database storage\n");
                    continue;
                }
                else {
                    printf("Error: out of memory\n");
                    continue;
                }
            }
        }

        if (strcmp(cmd, "delete") == 0) {
            char *name = strtok(NULL, " \n");

            if (name == NULL) {
                printf("Needs argument (name) for delete command\n");
            }
            else {
                DBResult code = db_delete(&db, name);

                if (code == DB_NOTFOUND) {
                    printf("Error: record of %s not found\n", name);
                    continue;
                }
                else {
                    printf("Successfully deleted record of %s\n", name);
                    continue;
                }
            }
        }

        if (strcmp(cmd, "listcmds") == 0) {
            printf("List of commands:\n");

            int count = sizeof(listCmds) / sizeof(listCmds[0]);

            for (int i = 0; i < count; i++) {
                printf("%s\n", listCmds[i]);
            }
        }

        if (strcmp(cmd, "list") == 0) {
            char *name = strtok(NULL, " \n");

            if (!db.size) {
                printf("Current database doesn't have any records inserted,\n use the insert command.\n");
            }

            if (name) {
                int idx = findIndexByName(&db, name);
                
                if (idx == DB_FAILURE) {
                    printf("Record of %s not found\n", name);
                    continue;
                }
                printf("Record %d: \n", idx);
                printf("---------------------------------\n");
                printf("Name: %s\n", name);
                printf("Score: %d\n", db.records[idx].score);
                printf("Id: %u\n", db.records[idx].id);
                printf("---------------------------------\n");
                continue;
            }

            for (size_t i = 0; i < db.size; i++) {
                printf("\nRecord %zu: \n", i);
                printf("---------------------------------\n");
                printf("Name: %s\n", db.records[i].name);
                printf("Score: %d\n", db.records[i].score);
                printf("Id: %u\n", db.records[i].id);
                printf("---------------------------------\n");
            }
        }

        if (strcmp(cmd, "replaceScore") == 0) {
            char *name = strtok(NULL, " \n");
            char *score = strtok(NULL, " \n");

            if (name == NULL || score == NULL) {
                printf("Needs arguments (name) and (score) for command 'replaceScore'\n");
                continue;
            }

            int parsedScore;

            if (!parseInt(score, &parsedScore)) {
                printf("Invalid score!\n");
                continue;
            }

            DBResult code = replaceScore(&db, name, parsedScore);

            if (code == DB_NOTFOUND) {
                printf("Error: record of %s was not found\n", name);
                continue;
            }

            printf("Successfully replaced the score on record of %s\n", name);
        }

        if (strcmp(cmd, "stats") == 0) {
            printf("--------------------------\n");
            printf("> Size: %zu\n", db.size);
            printf("> Capacity: %zu\n", db.capacity);
            printf("--------------------------\n");
        }

        if (strcmp(cmd, "destroy") == 0) {
            db_destroy(&db);
            printf("Resetted database\n");
        }

        if (strcmp(cmd, "exit") == 0) {
            printf("Leaving application\n");
            break;
        }
    }

    db_destroy(&db);
    return EXIT_SUCCESS;
}
