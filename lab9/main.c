// CSEN 11, Fall 24
// Lab 9: main
// Rayyan Hussain

#include "lab9.h"
#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

pthread_mutex_t lock;
pthread_t autosaver_thread;

int main(int argc, char *argv[]){
    if (argc < 3) {
    	printf("missing arguments\n");
    	return 1;
    }

    char *fileName = argv[1];
    readFile(fileName);
    
    pthread_mutex_init(&lock, NULL);
    pthread_create(&autosaver_thread, NULL, autosaver, (void*)argv[2]);
    
    int option;

    while (1) {
        printf("enter option (1: insert country\n 2: list countries\n 3: delete country\n 4: list countries backwards\n 5: show binary\n 0: exit): ");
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
            
            case 5:
            	readBinary(argv[2]);
            	break;

            case 0:
            	pthread_mutex_lock(&lock);
            	pthread_cancel(autosaver_thread);
            	pthread_mutex_unlock(&lock);
                printf("exit\n");
                saveFile(fileName);
                delete_all(head);
                return 0;

            default:
                printf("wrong option, try again\n\n");
        }
    }
}
