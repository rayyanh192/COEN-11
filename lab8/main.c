// CSEN 11, Fall 24
// Lab 8: main
// Rayyan Hussain

#include "lab8.h"

int main(int argc, char *argv[]){
    if (argc == 1){
        printf ("The name of the file is missing!\n");
        return 1;
    }

    char *fileName = argv[1];
    readFile(fileName);
    int option;

    while (1) {
        printf("enter option (1: insert country, 2: list countries, 3: delete country, 4: list countries backwards, 0: exit): ");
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
            
            case 4:
            	show_backwards(head);
            	break;

            case 0:
                printf("exit\n");
                saveFile(fileName);
                delete_all(head);
                return 0;

            default:
                printf("wrong option, try again\n\n");
        }
    }
}
