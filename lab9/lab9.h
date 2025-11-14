// CSEN 11, Fall 24
// Lab 9: main
// Rayyan Hussain

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
#include <pthread.h>

typedef struct countryNode {
    char country[20];
    int medals[3];
    struct countryNode *next;
    struct countryNode *prev;
} CountryNode;

extern CountryNode *head;
extern CountryNode *tail;

extern pthread_mutex_t lock;

void sort();
int insert(char *newCountry, int newMedal);
int deleteadjust(char *newCountry, int userMedal);
int deletecountry(char *newCountry);
int show_all();
int delete(char *newCountry, int userMedal);
void readFile(char *fileName);
void saveFile(char *fileName);
void readBinary(char *fileName);
void saveBinary(char *fileName);
void *autosaver(void *fileName);
void insertTail(char country[], int gold, int silver, int bronze);
void delete_all(CountryNode *node);
void show_backwards(CountryNode *node);

