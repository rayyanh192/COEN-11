// CSEN 11, Fall 24
// Lab 6: main
// Rayyan Hussain

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct countryNode {
    char country[20];
    int medals[3];
    struct countryNode *next;
    struct countryNode *prev;
} CountryNode;

CountryNode *head = NULL;
CountryNode *tail = NULL;

int main(void);
void sort();
int insert(char *newCountry, int newMedal);
int deleteadjust(char *newCountry, int userMedal);
int deletecountry(char *newCountry);
int show_all();
int delete(char *newCountry, int userMedal);

int insert(char *newCountry, int newMedal) {
    CountryNode *current = head;
    bool found = false;

    while (current != NULL) {
        if (strcmp(current->country, newCountry) == 0) {
            current->medals[newMedal]++;
            found = true;
            break;
        }
        current = current->next;
    }

    if (!found) {
        CountryNode *newNode = (CountryNode *)malloc(sizeof(CountryNode));
        strcpy(newNode->country, newCountry);
        newNode->medals[0] = newNode->medals[1] = newNode->medals[2] = 0;
        newNode->medals[newMedal]++;
        newNode->next = NULL;
        newNode->prev = tail;

        if (tail) {
            tail->next = newNode;
        } else {
            head = newNode;
        }
        tail = newNode;
    }

    sort();
    printf("added!\n\n");
    return 0;
}

void sort() {
    if (head == NULL || head->next == NULL) {
        return;
    }

    int swapped;
    CountryNode *current;
    CountryNode *last = NULL;

    do {
        swapped = 0;
        current = head;

        while (current->next != last) {
            int swapCondition = (current->medals[0] < current->next->medals[0]) ||
                (current->medals[0] == current->next->medals[0] && current->medals[1] < current->next->medals[1]) ||
                (current->medals[0] == current->next->medals[0] && current->medals[1] == current->next->medals[1] && current->medals[2] < current->next->medals[2]);

            if (swapCondition) {
                for (int i = 0; i < 3; i++) {
                    int tempMedal = current->medals[i];
                    current->medals[i] = current->next->medals[i];
                    current->next->medals[i] = tempMedal;
                }

                char tempCountry[20];
                strcpy(tempCountry, current->country);
                strcpy(current->country, current->next->country);
                strcpy(current->next->country, tempCountry);

                swapped = 1;
            }
            current = current->next;
        }
        last = current;
    } while (swapped);
}

int show_all() {
    printf("Country\t\t\tGold\tSilver\tBronze\n");
    CountryNode *current = head;

    while (current != NULL) {
        printf("%s\t\t\t%d\t%d\t%d\n", current->country, current->medals[0], current->medals[1], current->medals[2]);
        current = current->next;
    }
    return 0;
}

int delete(char *newCountry, int userMedal) {
    CountryNode *current = head;

    while (current != NULL) {
        if (strcmp(current->country, newCountry) == 0) {
            if (current->medals[userMedal] > 0) {
                current->medals[userMedal]--;

                if (current->medals[0] == 0 && current->medals[1] == 0 && current->medals[2] == 0) {
                    deletecountry(newCountry);
                } else {
                    deleteadjust(newCountry, userMedal);
                }
                return 0;
            } else {
                printf("No medals of this type to delete for %s.\n", newCountry);
                return 0;
            }
        }
        current = current->next;
    }

    printf("Country not found.\n");
    return 0;
}

int deletecountry(char *newCountry) {
    CountryNode *current = head;

    while (current != NULL) {
        if (strcmp(current->country, newCountry) == 0) {
            if (current->prev) {
                current->prev->next = current->next;
            } else {
                head = current->next;
            }
            if (current->next) {
                current->next->prev = current->prev;
            } else {
                tail = current->prev;
            }
            free(current);
            return 0;
        }
        current = current->next;
    }
    return 0;
}

int deleteadjust(char *newCountry, int userMedal) {
    sort();
    return 0;
}

int main(void) {
    int option;

    while (1) {
        printf("enter option (1: insert country, 2: list countries, 3: delete country, 0: exit): ");
        if (scanf("%d", &option) != 1) {
            printf("error\n");
            return 0;
        }

        char userCountry[20];
        int userMedal;

        switch (option) {
            case 1:
                printf("enter a country and then a medal (ex. USA 0): ");
                scanf("%s%d", userCountry, &userMedal);
                insert(userCountry, userMedal);
                break;

            case 2:
                show_all();
                break;

            case 3:
                printf("enter a country you would like to delete and the medal: ");
                scanf("%s%d", userCountry, &userMedal);
                delete(userCountry, userMedal);
                break;

            case 0:
                printf("exit\n");
                return 0;

            default:
                printf("wrong option, try again\n\n");
        }
    }
}
