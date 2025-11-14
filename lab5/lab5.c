 //      CSEN 11, Fall 24
//      Lab 5: main
//      Silvia Figueira
//

// include directories
#include    <stdio.h>
#include    <string.h>

// global variables
int counter = 0;
int deleteCounter = 0;
char latestMedal[10];
int lastMedalCount;

union medalInfo {
    char athlete[30];
    int teamSize;
};

typedef struct countryList {
    char countries[20];
    int medals[3];
    int team;
    union medalInfo info;
} COUNTRIES;
COUNTRIES countryArray[10];

// functions
int main(void);
void sort();
int insert(char *newCountry, int newMedal, int team, char* name, int teamNumber);
int deleteadjust(char *newCountry, int userMedal);
int deletecountry(char *newCountry);
int show_all();
int delete(char *newCountry, int userMedal);
void show_all_medal(void);

void sort() {
    for (int i = 0; i < counter - 1; i++) {
        for (int j = i + 1; j < counter; j++) {
            if (countryArray[j].medals[0] > countryArray[i].medals[0] ||
                (countryArray[j].medals[0] == countryArray[i].medals[0] && countryArray[j].medals[1] > countryArray[i].medals[1]) ||
                (countryArray[j].medals[0] == countryArray[i].medals[0] && countryArray[j].medals[1] == countryArray[i].medals[1] && countryArray[j].medals[2] > countryArray[i].medals[2])) {

                COUNTRIES temp = countryArray[i];
                countryArray[i] = countryArray[j];
                countryArray[j] = temp;
            }
        }
    }
}

int insert(char *newCountry, int newMedal, int team, char* name, int teamNumber) {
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
    lastMedalCount = tempCounter;
    ptr->team = team;
    if (ptr->team == 0) {
    	strcpy(ptr->info.athlete, name);
    	printf("%s", ptr->info.athlete);
    } else {
    	ptr->info.teamSize = teamNumber;
    	printf("%d", teamNumber);
    }

    switch (newMedal) {
        case 0:
            ptr->medals[0]++;
            printf("added!\n\n");
            strcpy(latestMedal, "Gold");
            break;
        case 1:
            ptr->medals[1]++;
            printf("added!\n\n");
            strcpy(latestMedal, "Silver");
            break;
        case 2:
            ptr->medals[2]++;
            printf("added!\n\n");
            strcpy(latestMedal, "Bronze");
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

void show_last_medal(void) {
	for (int i = 0; i < counter; i++) {
		if (countryArray[i].team == 0) {
			printf("Country:\t%s\t\tAthlete Name:\t%s\n", countryArray[i].countries, countryArray[i].info.athlete);
		} else {
			printf("Country:\t%s\t\tTeam Size:\t%d\n", countryArray[i].countries, countryArray[i].info.teamSize);
		}
	}

	return;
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
    int team;
    char athleteName[30];
    int teamSize;

    while (1) {
        printf("enter option (1: insert country, 2: list countries, 3: delete country, 4: show last medal, 0: exit\n");
        if (scanf("%d", &option) != 1) {
            printf("error\n");
            return 0;
        }

        switch (option) {
            case 1:
                printf("enter a country and then a medal, and then ");
                printf("enter the team flag:");
                printf("0 individual and 1 for team");
                printf("example: USA 0 1\n");
                char userCountry[20];
                int userMedal;
                scanf("%s%d%d", userCountry, &userMedal, &team);
                if (team == 0) {
                	printf("enter athlete name: ");
                	scanf("%s", athleteName);
                } else if (team == 1) {
                	printf("enter size of team: ");
                	scanf("%d", &teamSize);
                } else {
                	printf("invalid input");
                	break;
                }
                insert(userCountry, userMedal, team, athleteName, teamSize);
                break;

            case 2:
                show_all();
                break;

            case 3:
                printf("enter a country you would like to delete and the medal: ");
                scanf("%s%d", userCountry, &userMedal);
                delete(userCountry, userMedal);
                break;
                
            case 4:
            	show_last_medal();
            	break;
            	
            case 0:
                printf("exit\n");
                return 0;

            default:
                printf("wrong option, try again\n\n");
        }
    }
}
