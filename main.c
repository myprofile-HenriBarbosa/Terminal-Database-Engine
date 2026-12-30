#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include "database/database.h"
#include "utils/utils.h"
#include "storage/storage.h"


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
        "exit",
        "save",
        "load"
    };

    while (1) {
        printf("\nType a command:\n");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        char *cmd = strtok(input, " \n");
        if (cmd == NULL) continue;

        if (strcmp(cmd, "insert") == 0) {
            char *name = strtok(NULL, " \n");
            char *score = strtok(NULL, " \n");

            if (name == NULL || score == NULL) {
                printf("\nNeeds argument (name) and (score) for insert command\n");
                continue;
            }

            if (isdigit((unsigned char)name[0])) {
                printf("\nFirst letter of argument (name) can't contain a digit\n");
            }
            
            int parsedScore;

            if (!parseInt(score, &parsedScore)) {
                printf("\nInvalid third argument (score)\n");
                continue;
            }

            DBResult code = db_insert(&db, name, parsedScore);

            const char *result = db_handlerror(code);
            printf("%s\n", result);
            continue;
        }

        if (strcmp(cmd, "delete") == 0) {
            char *name = strtok(NULL, " \n");

            if (name == NULL) {
                printf("\nNeeds argument (name) for delete command\n");
            }
            else {
                DBResult code = db_delete(&db, name);

                if (code == DB_NOTFOUND) {
                    printf("\nError: record of %s not found\n", name);
                    continue;
                }
                else {
                    printf("\nSuccessfully deleted record of %s\n", name);
                    continue;
                }
            }
        }

        if (strcmp(cmd, "listcmds") == 0) {
            printf("\nList of commands:\n");

            int count = sizeof(listCmds) / sizeof(listCmds[0]);

            for (int i = 0; i < count; i++) {
                printf("%s\n", listCmds[i]);
            }
        }

        if (strcmp(cmd, "list") == 0) {
            char *name = strtok(NULL, " \n");

            if (!db.size) {
                printf("\nCurrent database doesn't have any records inserted,\n use the insert command.\n");
            }

            if (name) {
                signed int idx = findIndexByName(&db, name);
                
                if (idx == DB_NOTFOUND) {
                    printf("\nRecord of %s not found\n", name);
                    continue;
                }
                printf("\nRecord %d: \n", idx);
                printf("---------------------------------\n");
                printf("Name: %s\n", name);
                printf("Score: %d\n", db.records[idx].score);
                printf("Id: %u\n", db.records[idx].id);
                printf("---------------------------------\n");
                continue;
            }

            for (size_t i = 0; i < db.size; i++) {
                printf("\nRecord %zu: ", i);
                printf("\n---------------------------------\n");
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
                printf("\nNeeds arguments (name) and (score) for command 'replaceScore'\n");
                continue;
            }

            int parsedScore;

            if (!parseInt(score, &parsedScore)) {
                printf("\nInvalid score!\n");
                continue;
            }

            DBResult code = replaceScore(&db, name, parsedScore);

            if (code == DB_NOTFOUND) {
                printf("\nError: record of %s was not found\n", name);
                continue;
            }

            printf("\nSuccessfully replaced the score on record of %s\n", name);
        }

        if (strcmp(cmd, "stats") == 0) {
            char *next = strtok(NULL, " \n");

            if (next) {
                printf("\n'stats' command doesn't need any arguments\n");
            }

            printf("\n--------------------------\n");
            printf("> Size: %zu\n", db.size);
            printf("> Capacity: %zu\n", db.capacity);
            printf("\n--------------------------\n");
        }

        if (strcmp(cmd, "destroy") == 0) {
            db_destroy(&db);
            printf("\nResetted database\n");
        }

        if (strcmp(cmd, "exit") == 0) {
            printf("\nLeaving application\n");
            break;
        }

        if (strcmp(cmd, "save") == 0) {
            char *filename = strtok(NULL, " \n");
            if (!filename) {
                printf("Command 'save' needs argument (filename)\n");
                continue;
            }

            size_t len = strlen(filename);

                          //condition is true when different
                          // vvv
            if (len < 5 || strcmp(filename + len - 4, ".bin")) {
                printf("Please input a valid file name\n");
                continue;
            }

            DBResult code = db_save(&db, filename);

            if (code == DB_NOTFOUND) {
                printf("\nCouldn't find file\n");
                continue;
            }

            if (code == DB_OVERFLOW) {
                printf("\nAn Overflow occured while saving the file\n");
                continue;
            }
            
            if (code == DB_WRITE_ERR) {
                printf("\nError while writing to the file\n");
                continue;
            }

            if (code == DB_FILE_ERR) {
                printf("\nError while closing the file\n");
                continue;
            }

            printf("Successfully saved Database data into %s\n", filename);
        }

        if (strcmp(cmd, "load") == 0) {
            char *filename = strtok(NULL, " \n");
            if (!filename) {
                printf("\nCommand 'load' needs argument (filename)\n");
                continue;
            }    

            size_t len = strlen(filename);

                          //condition is true when different
                          // vvv
            if (len < 5 || strcmp(filename + len - 4, ".bin")) {
                printf("\nPlease input a valid file name\n");
                continue;
            }

            DBResult code = db_load(&db, filename);

            if (code == DB_MEMORY_ERR) {
                perror("\nMemory error\n");
                continue;
            }

            if (code == DB_OVERFLOW) {
                printf("\nInteger overflow error\n");
                continue;
            }

            if (code == DB_READ_ERR) {
                printf("\nAn error occured while retrieving info from database\n");
                continue;
            }

            printf("\nSuccessfully loaded database from %s\n", filename);
            continue;
        }
    }

    db_destroy(&db);
    return EXIT_SUCCESS;
}
