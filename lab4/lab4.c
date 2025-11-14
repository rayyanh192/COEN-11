//      CSEN 11, Fall 24
//      Lab 4: main
//      Silvia Figueira
//

// include directories
#include    <stdio.h>
#include    <string.h>

// global variables
typedef struct countryList {
    char countries[20];
    int medals[3];
} COUNTRIES;
COUNTRIES countryArray[10];
int counter = 0;
int deleteCounter = 0;

// functions
int main(void);
void sort();
int insert(char *newCountry, int newMedal);
int deleteadjust(char *newCountry, int userMedal);
int deletecountry(char *newCountry);
int show_all();
int delete(char *newCountry, int userMedal);

void sort() {
    for (int i = counter - 1; i > 0; i--) {
        if (countryArray[i].medals[0] > countryArray[i - 1].medals[0] || 
            (countryArray[i].medals[0] == countryArray[i - 1].medals[0] && countryArray[i].medals[1] > countryArray[i - 1].medals[1]) ||
            (countryArray[i].medals[0] == countryArray[i - 1].medals[0] && countryArray[i].medals[1] == countryArray[i - 1].medals[1] && countryArray[i].medals[2] > countryArray[i - 1].medals[2])) {
            
            for (int j = 0; j < 3; j++) {
                int temp = countryArray[i].medals[j];
                countryArray[i].medals[j] = countryArray[i - 1].medals[j];
                countryArray[i - 1].medals[j] = temp;
            }

            COUNTRIES tempCountry;
            strcpy(tempCountry.countries, countryArray[i].countries);
            strcpy(countryArray[i].countries, countryArray[i - 1].countries);
            strcpy(countryArray[i - 1].countries, tempCountry.countries);
        }
    }
}

int insert(char *newCountry, int newMedal) {
    if (counter >= 10) {
        printf("Sorry, you have reached the limit on countries\n");
        return 0;
    }

    COUNTRIES *ptr = countryArray;
    int tempCounter = counter;
    
    for (int i = 0; i < 10; i++, ptr++) {
        if (strcmp(newCountry, ptr->countries) == 0) {
            tempCounter = i;
        }
    }

    if (tempCounter == counter) {
        strcpy(countryArray[counter].countries, newCountry);
        counter++;
    }

    ptr = &countryArray[tempCounter];

    switch (newMedal) {
        case 0:
            ptr->medals[0]++;
            printf("added!\n\n");
            break;
        case 1:
            ptr->medals[1]++;
            printf("added!\n\n");
            break;
        case 2:
            ptr->medals[2]++;
            printf("added!\n\n");
            break;
        default:
            printf("invalid option\n\n");
    }

    sort();

    return 0;
}

int deleteadjust(char *newCountry, int userMedal) {
    sort();
    return 0;
}

int deletecountry(char *newCountry) {
    COUNTRIES *ptr = &countryArray[deleteCounter];

    for (int i = deleteCounter; i < counter; i++, ptr++) {
        strcpy(ptr->countries, countryArray[i + 1].countries);
        for (int j = 0; j < 3; j++) {
            ptr->medals[j] = countryArray[i + 1].medals[j];
        }
    }
    counter--;
    return 0;
}

int show_all() {
    COUNTRIES *ptr = countryArray;
    printf("Country\t\t\tGold\t\tSilver\t\tBronze\n");
    for (int i = 0; i < counter; i++, ptr++) {
        printf("%s\t\t\t%d\t\t%d\t\t%d\n", ptr->countries, ptr->medals[0], ptr->medals[1], ptr->medals[2]);
    }
    return 0;
}

int delete(char *newCountry, int userMedal) {
    if ((userMedal < 0) || (userMedal > 2)) {
        printf("invalid country and/or medal\n\n");
        return 0;
    }

    int totalMedals = 0;
    for (int i = 0; i < counter; i++) {
        if (strcmp(newCountry, countryArray[i].countries) == 0) {
            deleteCounter = i;
            totalMedals = countryArray[i].medals[0] + countryArray[i].medals[1] + countryArray[i].medals[2];

            if ((totalMedals <= 1) && (countryArray[deleteCounter].medals[userMedal] > 0)) {
                deletecountry(newCountry);
            } else if (countryArray[deleteCounter].medals[userMedal] > 0) {
                countryArray[deleteCounter].medals[userMedal]--;
                deleteadjust(newCountry, userMedal);
            } else {
                printf("invalid medal\n\n");
            }
            return 0;
        }
    }
    printf("invalid country and/or medal\n\n");
    return 0;
}

int main(void) {
    int option;

    while (1) {
        printf("enter option (1: insert country, 2: list countries, 3: delete country, 0: exit\n");
        if (scanf("%d", &option) != 1) {
            printf("error\n");
            return 0;
        }

        switch (option) {
            case 1:
                printf("enter a country and then a medal (ex. USA 0): ");
                char userCountry[20];
                int userMedal;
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
