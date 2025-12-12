#include <stdio.h>
#include <string.h>
#include "givenA3.h"

// Function To Read Information In A File And Enter It Into The Given Arrays
int readFromFile (char fName [30], char playerNames [NUMBER_PLAYERS][MAX_LEN_PNAME], char countryNames [NUMBER_PLAYERS][MAX_LEN_CNAME], int data [NUMBER_PLAYERS][6]){
 
    char firstName[50], lastName[50];
    int i = 0;

    // Open The File Entered By The User In Read Mode
    FILE * inFile = fopen(fName, "r");

    // Returns -1 If The File Is Not Found
    if (inFile == NULL){
        return -1; 
    }

    // Populates Array playerNames With Names Of Players, countryNames With Names Of Countries, And data With The Rank, Age, Matches, Aces, Double Faults And Service Games Won 
    while (i < NUMBER_PLAYERS && fscanf(inFile, "%s %s %s %d %d %d %d %d %d", firstName, lastName, countryNames[i], &data[i][0], &data[i][1], &data[i][2], &data[i][3], &data[i][4], &data[i][5]) == 9){
        
        // Adds Players First Name To The playerNames String
        strcpy(playerNames[i], firstName);

        // Add Space Inbetween
        strcat(playerNames[i], " ");

        // Adds Player Last Name To The playerNames String
        strcat(playerNames[i], lastName);

        i++;
    }

    // Closes File    
    fclose(inFile);

    // Returns 1 To Confirm Arrays Are Populated
    return 1;  
}

// Function To Find How Many Ranked Player A Given Country Has
int howManyFromCountryX (char playerNames[NUMBER_PLAYERS][MAX_LEN_PNAME], char countryNames[NUMBER_PLAYERS][MAX_LEN_CNAME], int data[NUMBER_PLAYERS][6], char whichCountry[MAX_LEN_CNAME]){

    // Declare Variables
    int count = 0;

    // Itterates Through The Country Of Each Player
    for(int i = 0; i < NUMBER_PLAYERS; i++){

        // If Country Names And Country Entered By The User Are Equal
        if(strcmp(countryNames[i], whichCountry) == 0){

            // Prints The Players Name, Country, And Rank 
            printf("%s, %s, (Rank %d)\n", playerNames[i], countryNames[i], data[i][0]);

            count++;
        }
    }

    // Returns The Number Of Players From The Selected Country
    return count;

}

// Function To Find The Oldest Or Youngest Player(s) And Their Age
int oldOrYoung (int data [NUMBER_PLAYERS][6], int whichOne, int * howMany){

    // Declare Variables 
    int age = data[0][1], currentAge;
    *howMany = 1;
    

    // Itterated Though Each Age
    for(int i = 1; i < NUMBER_PLAYERS; i++){  

        currentAge = data[i][1];  
        
        // If User Wants To Find The Oldest Player
        if (whichOne == 1){

            // If The Current Oldest Age Is Greater Than Oldest Age, Update Oldest Age
            if(currentAge > age){
                age = currentAge;

                // Set Count To 1
                *howMany = 1;
            }

            // If Ages Are Equal Then Increase Count
            else if(age == currentAge){
                (*howMany)++;
            }
        }

        // If User Wants To Find The Youngest Player
        else if (whichOne == 2){

            // If Current Age Is Less Than Youngest Player Update Youngest Age
            if(currentAge < age){
                age = currentAge;

                // Set Count To 1
                *howMany = 1;
            }

            // If Ages Are Equal Then Increase Count
            else if(age == currentAge){
                (*howMany)++;
            }
        }
    }

    // Return The Age Of The Youngest Or Oldest Player(s)
    return age;
}

// Function To Calculate The Average Of Aces Of Player Between A Range Entered By The User
float avgNumberAcesRanksXToY (int data [NUMBER_PLAYERS][6], int lower, int upper){

    // Declare Variables
    int totalAces = 0, count = 0, rank; 
    float average;

    // If The Calculation Is Imposible Then Return -1
    if(lower > upper){
        return -1.0;
    }

    // Iterates Through The Rank Of Each Player
    for(int i = 0; i < NUMBER_PLAYERS; i++){
        rank = data [i][0];

        // If Player Is Within The Range Of Ranks Entered By The User
        if(rank >= lower && rank <= upper){
            
            // Adds Players Total Aces To The Overall Total
            totalAces += data[i][3];

            // Increase Count Of Players
            count++;
        }
    }

    // Calculates Average As A Float
    average = (float)totalAces / count;

    // Returns The Average
    return average;
}

// Function To Print A Histogram Of Matches Played
void printVerticalHistogramMatches(int data[NUMBER_PLAYERS][6]){
    
    // Declare Variables
    int matches[NUMBER_PLAYERS], minMatches = data[0][2], maxMatches = 0; 

    // Itterate Through Each Player
    for (int i = 0; i < NUMBER_PLAYERS; i++){

        // If A Player Has Played Less Than The Previous Minimum Of Matches Update The Minimum Amount Of Matches Played
        if (data[i][2] < minMatches){
            minMatches = data[i][2];
        }
    }

    // Subtracts Each Match Value With (minimum value of matches – 1)
    for (int i = 0; i < NUMBER_PLAYERS; i++){
        matches[i] = data[i][2] - (minMatches - 1);
    }

    // Iterates Through Each Player
    for (int i = 0; i < NUMBER_PLAYERS; i++){

        // If A Player Has Played More Than The Previous Maximum Of Matches Update The Maximum Amount Of Matches Played
        if (matches[i] > maxMatches){
            maxMatches = matches[i];
        }
    }

    // Iterates Through Each Player And Prints Their Matches Played At The Top Of The Histogram
    for (int i = 0; i < NUMBER_PLAYERS; i++){
        printf(" %d ", data[i][2]);
    }

    printf("\n");

    // Handles Each Row Of The Histogram (Starts At Maximum Matches And Reduces Untill 0)
    for (int row = maxMatches; row > 0; row--){

        // Handels Each Collumn Of The Historam (Columns Will Always Be Equal To The Number)
        for (int col = 0; col < NUMBER_PLAYERS; col++){
            
            // If The Player Has Played That Many Matches Print Star
            if (matches[col] >= row){
                printf(" * ");
            } 

            // Prints Space To Seperate
            else{
                printf("   ");
            }
        }

        printf("\n");
    }

    // Prints The Bottem Bar
    for (int i = 1; i <= NUMBER_PLAYERS; i++){
        printf("---");
    }
    printf("\n");

    // Prints Player Ranks
    for (int i = 1; i <= NUMBER_PLAYERS; i++){

        // If Rank Is A Single Digit
        if (i < 10){
            
            // Print It With Spaces On Either Side
            printf(" %d ", i);
        } 

        // If Rank Is Double Digits
        else{

            // Print It With A Space On The Right
            printf("%d ", i);
        }
    }

    printf("\n");
}

void rankTopN (char playerNames [NUMBER_PLAYERS][MAX_LEN_PNAME], char countryNames [NUMBER_PLAYERS][MAX_LEN_CNAME], int data [NUMBER_PLAYERS][6], int whichOne, int n){
    
    // Declare Variables
    int temp, statColumn, index, leaders[NUMBER_PLAYERS];

    // Prints The Header
    printf("Top %d players ranked on ", n);

    // If User Wants To Calculate Ace Leaders
    if(whichOne == 1){

        printf("Aces\n\n");

        // Updates Column Where Aces Are
        statColumn = 3; 
    }

    // If User Wants To Calculate Double Fault Leaders
    else if(whichOne == 2){

        printf("Double Faults\n\n");

        // Updates Column Where Double Faults Are
        statColumn = 4;
    }

    // If User Wants To Calculate Service Games Won
    else{

        printf("Service Games Won\n\n");

        // Updates Column Where Service Fames Won Are
        statColumn = 5;
    }    

     // Initialize The Array With Values From 0 - NUMBER_PLAYERS
    for(int i = 0; i < NUMBER_PLAYERS; i++){
        leaders[i] = i;
    }

    // Itterates Through Players With The Second For Loop Always Staying One Ahead To Contrast Stats
    for(int firstPlayer = 0; firstPlayer < NUMBER_PLAYERS - 1; firstPlayer++){
        for(int secondPlayer = firstPlayer + 1; secondPlayer < NUMBER_PLAYERS; secondPlayer++){

            // If The Two Players Stats Are Not In The Right Order
            if(data[leaders[firstPlayer]][statColumn] < data[leaders[secondPlayer]][statColumn]){

                // Set Player One's Stats As A Temporory Value
                temp = leaders[firstPlayer];

                // Switches Second Player Ahead Of First Player
                leaders[firstPlayer] = leaders[secondPlayer];

                // Moves Temporory Value Of First Player Behind Second Player 
                leaders[secondPlayer] = temp;
            }
        }
    }

    // Takes The Top n Leaders Specified By The User
    for(int i = 0; i < n; i++){
        index = leaders[i];

        // Prints The Final Statment With Player Name, Country, Stats, And Players Rank
        printf("%s, %s, %d, (Rank %d)\n", playerNames[index], countryNames[index], data[index][statColumn], data[index][0]);   
    }
}