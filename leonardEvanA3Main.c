#include "givenA3.h"
#include <stdio.h>
#include <string.h>

int main (int argc, char * argv[]) {

    // Declare Varables 
    char fName[30] = "data.txt", playerNames[NUMBER_PLAYERS][MAX_LEN_PNAME], countryNames[NUMBER_PLAYERS][MAX_LEN_CNAME], whichCountry[MAX_LEN_CNAME], whichAge[5];
    int data[NUMBER_PLAYERS][6], choice, response, countries, whichOne, oldestOrYoungest, howMany, upper, lower, pick, nPlayers;
    float average;

    // Call Function To Read Data From The File
    response = readFromFile (fName, playerNames, countryNames, data); // Call For Task 1

    // If Response Is Not 1 Then There Is An Error
    if(response != 1){
        printf("Error: File not found.\n");
    }

    // Main Menu
    do {

        // Prints The Main Menu
        printf ("\nHere is the menu - enter a number between 1 and 6 \n\n");
        printf ("1.   Given a country name, find the total number of players from that country \n");
        printf ("2.   Based on user's choice, find the age and count of the youngest or oldest player (s) \n");
        printf ("3.   Find the average number of aces among players ranked from x to y \n");
        printf ("4.   Print a vertical histogram of the number of matches played \n");
        printf ("5.   Rank the top N players based on the number of aces, double faults or Service Games Won \n");
        printf ("6.   Exit \n");
        
        // Prompts User To Enter Their Choice
        printf ("Enter your choice: ");
        scanf ("%d", &choice);
        printf("\n");
        
        // Validates Users Choice 
        while(choice != 1 && choice != 2 && choice != 3 && choice != 4 && choice != 5 && choice != 6){
            
            // Propts User To Enter A Valid Choice
            printf("%d Is not a valid choice, please enter either 1, 2, 3, 4, 5, 6\n", choice);

            // Prompts User To Enter Their Choice
            printf ("Enter your choice: ");
            scanf ("%d", &choice);
        }
       
        switch (choice) {
            case 1:

                // Prompts User To Enter The Country
                printf("Which country? ");
                scanf("%s",whichCountry);
                printf("\n");

                // Calls Function To Print The Player(s) From A Given Country, Their Country, And Their Rank 
                countries = howManyFromCountryX (playerNames, countryNames, data, whichCountry); // Call For Task 2

                printf("\n");

                // Tells The User How Many Ranked Players Their Country Has
                printf("%s has %d ranked players\n", whichCountry, countries);
              
                break;

            case 2:
                
                do{
                    // Prompts User To Enter "young" or "old"
                    printf("Type old for oldest or young for youngest: ");
                    scanf("%s",whichAge);
                    printf("\n");
                }while(strcmp(whichAge, "young") != 0 && strcmp(whichAge, "old") != 0); // Validates Users Input 


                if(strcmp(whichAge, "old") == 0){

                    // 1 For Oldest
                    whichOne = 1;
                    
                    // Calls Function To Calculate How Many Oldest Player(s) And Their Age 
                    oldestOrYoungest = oldOrYoung (data, whichOne, &howMany); // Call For Task 3

                    // Outputs The Functions Results
                    printf("There is %d player who is the oldest and their age is %d\n", howMany, oldestOrYoungest);
                }

                else{

                    // 2 For Youngest
                    whichOne = 2;

                    // Calls Function To Calculate How Many Youngest Player(s) And Their Age
                    oldestOrYoungest = oldOrYoung (data, whichOne, &howMany); // Call For Task 3

                    // Outputs The Functions Results 
                    printf("There is %d player who is the youngest and their age is %d\n", howMany, oldestOrYoungest);
                }

                break;
            
            case 3:

                do{
                    // Prompts User To Enter Lower Limit
                    printf("Enter an integer: ");
                    scanf("%d", &lower);

                }while(lower < 1 || lower > NUMBER_PLAYERS); // Validates The Users Input

                do{
                    // Prompts User To Enter Upper Limit
                    printf("Enter another integer: ");
                    scanf("%d", &upper);

                }while(upper < 1 || upper > NUMBER_PLAYERS); // Validates The Users Input
                
                // Calcuates Average Of Aces Between Upper And Lower Limits
                average = avgNumberAcesRanksXToY(data, lower, upper);

                printf("\n");

                // Prints Average Aces For Upper And Lower Limit
                printf("Average of aces for all players ranked %d to %d = %.2f", lower, upper, average);

                printf("\n");

                break;

            case 4:

                // Calls Finction To Print Histogram Representation Of Matchs Played By Each Rank
                printVerticalHistogramMatches(data);

                break;

            case 5:

                do{

                    // Prompts User To Enter Their Pick
                    printf("Enter 1 if you want to rank top N players based on the number of aces, 2 for number of double faults, 3 for number of service games 1: ");
                    scanf("%d",&pick);

                }while(pick != 1 && pick != 2 && pick != 3); // Repeats Untill The User Enters A Valid Choice

                do{

                    // Prompts User To Enter How Many Players
                    printf("How many players data do you want to see? ");
                    scanf("%d",&nPlayers);

                }while(nPlayers < 1 || nPlayers > NUMBER_PLAYERS); // Repeats Untill The User Enters A Valid Choice

                rankTopN(playerNames, countryNames, data, pick, nPlayers);

                break;
            
            case 6: printf ("Goodbye\n");
              break;
        }
        
    } while (choice != 6);
    
    
   return 0;
}

