#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int max(int a, int b){
    return (a > b) ? a : b;
}

//  Input validation function (C version)
int getValidInteger(const char message[]){
    char input[100];

    while(1){
        printf("%s", message);
        fgets(input, sizeof(input), stdin);

        // remove newline
        input[strcspn(input, "\n")] = '\0';

        if(strlen(input) == 0){
            printf("Invalid input. Empty string.\n");
            continue;
        }

        //  Reject negative directly
        if(input[0] == '-'){
            printf("Negative values not allowed.\n");
            continue;
        }

        int valid = 1;

        for(int i = 0; i < strlen(input); i++){
            if(!isdigit(input[i])){
                valid = 0;
                break;
            }
        }

        if(valid){
            return atoi(input);
        } else {
            printf("Invalid input. Enter integer only.\n");
        }
    }
}

int main(){

    int n;
    while(1){
        n = getValidInteger("Enter number of items: ");
        if(n <= 0){
            printf("Number must be > 0\n");
        } else break;
    }

    int profit[n], weight[n];

    printf("\nEnter profits:\n");
    for(int i = 0; i < n; i++){
        char msg[50];
        sprintf(msg, "Profit of item %d: ", i+1);
        profit[i] = getValidInteger(msg);
    }

    printf("\nEnter weights:\n");
    for(int i = 0; i < n; i++){
        while(1){
            char msg[50];
            sprintf(msg, "Weight of item %d: ", i+1);
            weight[i] = getValidInteger(msg);

            if(weight[i] <= 0){
                printf("Weight must be > 0\n");
            } else break;
        }
    }

    int W;
    while(1){
        W = getValidInteger("\nEnter capacity: ");  
        if(W <= 0){
            printf("Capacity must be > 0\n");
        } else break;
    }

    int dp[n+1][W+1];

    // initialize
    for(int i = 0; i <= n; i++){
        for(int w = 0; w <= W; w++){
            dp[i][w] = 0;
        }
    }

    // fill dp
    for(int i = 1; i <= n; i++){
        for(int w = 1; w <= W; w++){

            if(weight[i-1] <= w){
                dp[i][w] = max(
                    profit[i-1] + dp[i-1][w - weight[i-1]],
                    dp[i-1][w]
                );
            }
            else{
                dp[i][w] = dp[i-1][w];
            }
        }
    }

    printf("\n===== RESULT =====\n");
    printf("Maximum Profit = %d\n", dp[n][W]);

    return 0;
}

