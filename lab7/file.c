// CSEN 11, Fall 24
// Lab 7: file
// Rayyan Hussain

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "lab7.h"


void readFile(char *fileName) {
	FILE *file = fopen(fileName, "r");
	if (file == NULL) {
		printf("The file could not be read");
		return;
	}
	
	char country[20];
	int gold;
	int silver;
	int bronze;
	
	while(fscanf(file, "%s %d %d %d", country, &gold, &silver, &bronze) == 4) {
		insertTail(country, gold, silver, bronze);
	}
	fclose(file);
}

void insertTail(char country[], int gold, int silver, int bronze) {
	CountryNode *new = (CountryNode*)malloc(sizeof(CountryNode));
	
	if (new == NULL) {
		printf("Computer out of memory");
		return;
	}
	
	strcpy(new->country, country);
	new->medals[0] = gold;
	new->medals[1] = silver;
	new->medals[2] = bronze;
	new->next = NULL;
	new->prev = NULL;
	
	if (head == NULL) {
		head = new;
		tail = new;
	} else {
		tail->next = new;
		new->prev = tail;
		tail = new;
	}
}

void saveFile(char *fileName) {
	FILE *file = fopen(fileName, "w");
	if (file == NULL) {
		printf("The file could not be written");
		return;
	}
	
	CountryNode *current = head;
	
	while (current != NULL) {
		fprintf(file, "%s\t%d\t%d\t%d\n", current->country, current->medals[0], current->medals[1], current->medals[2]);
		current = current->next;
	}
	fclose(file);
}
