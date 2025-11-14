
//      CSEN 11, Fall 24
//      Lab 1: main
//      Silvia Figueira
//


//  includes
#include	<stdio.h>
#include <string.h>


// defines

// global variables
char countries[10][20];
int medals[10][3];
int counter = 0;

// functions
int	main (void);

int insert(char *newCountry, int newMedal) {
	if (counter >= 10) {
		printf("Sorry, you have reached the limit on countries\n");
		return 0;
	}
	int tempCounter = counter;
	for (int i = 0; i < 10; i++) {
		if(strcmp(newCountry, countries[i]) == 0) {
			tempCounter = i;
		}
	}
	if (tempCounter == counter) {
		strcpy(countries[counter], newCountry);
		counter++;
	}

	switch (newMedal) {
		case 0:
			medals[tempCounter][0]++;
			printf("added!\n\n");
			break;
		case 1:
			medals[tempCounter][1]++;
			printf("added!\n\n");
			break;
		case 2:
			medals[tempCounter][2]++;
			printf("added!\n\n");
			break;
		default:
			printf("invalid option\n\n");
	}
	
	for (int i = counter-1; i >0; i--) {
		if(medals[i][0] > medals[i-1][0]) {
			char temp = medals[i][0];
			medals[i][0] = medals[i-1][0];
			medals[i-1][0] = temp;
			
			temp = medals[i][1];
			medals[i][1] = medals[i-1][1];
			medals[i-1][1] = temp;
			
			temp = medals[i][2];
			medals[i][2] = medals[i-1][2];
			medals[i-1][2] = temp;
			
			strcpy(newCountry, countries[i]);
			strcpy(countries[i], countries[i-1]);
			strcpy(countries[i-1], newCountry);
		}
		
		else if(medals[i][0] == medals[i-1][0]) {
			if(medals[i][1] > medals[i-1][1]) {
				char temp = medals[i][0];
				medals[i][0] = medals[i-1][0];
				medals[i-1][0] = temp;
			
				temp = medals[i][1];
				medals[i][1] = medals[i-1][1];
				medals[i-1][1] = temp;
			
				temp = medals[i][2];
				medals[i][2] = medals[i-1][2];
				medals[i-1][2] = temp;
			
				strcpy(newCountry, countries[i]);
				strcpy(countries[i], countries[i-1]);
				strcpy(countries[i-1], newCountry);
			}
		}
		
		else if(medals[i][1] == medals[i-1][1]) {
			if(medals[i][2] > medals[i-1][2]) {
				char temp = medals[i][0];
				medals[i][0] = medals[i-1][0];
				medals[i-1][0] = temp;
			
				temp = medals[i][1];
				medals[i][1] = medals[i-1][1];
				medals[i-1][1] = temp;
			
				temp = medals[i][2];
				medals[i][2] = medals[i-1][2];
				medals[i-1][2] = temp;
			
				strcpy(newCountry, countries[i]);
				strcpy(countries[i], countries[i-1]);
				strcpy(countries[i-1], newCountry);
			}
		}
		
	}
	
	return 0;
}

int show_all() {
	printf("Country\t\t\tGold\t\tSilver\t\tBronze\n");
	
	for (int i = 0; i < counter; i++) {
		printf("%s\t\t\t%d\t\t%d\t\t%d\n", countries[i], medals[i][0], medals[i][1], medals[i][2]);
	}
	return 0;
}

/*
 *********************
 *   main
 *********************
 */
int 
main (void)
{
	int option;

	while (1)
	{
		printf ("enter option (1: insert country, 2: list countries, 0: exit\n");
		if (scanf("%d", &option) != 1) {
			printf("error\n");
			return 0;
		}

		switch (option)
		{
			case 1:
				printf("enter a country and then a medal (ex. USA 0): ");
				char userCountry[20];
				int userMedal;
				scanf("%s%d", &userCountry, &userMedal);
				insert(userCountry, userMedal);
				break;

			case 2:
				show_all();
				break;

			case 0:
				printf ("exit\n");
				return 0;

			default:
				printf ("wrong option, try again\n\n");
		}

	}	

}
