#include <stdio.h>
#include <string.h>

void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[],int *count){
    int isbn, qty;
    float price;
    char title[50];

    printf("Enter the isbn of book:");
    scanf("%d", &isbn);

    for(int i = 0; i < *count; i++){
        if(isbns[i] == isbn){
            printf("Error: Same ISBN of the Book!!");
            return;
        }
    }

    printf("Enter the title of the book:");
    getchar();
    fgets(title, 50, stdin);
    title[strcspn(title, "\n")] = '\0';

    printf("Enter book price:");
    scanf("%f", &price);

    printf("Enter the quantity of the book:");
    scanf(" %d", &qty);

    isbns[*count] = isbn;
    prices[*count] = price;
    quantities[*count] = qty;
    strcpy(titles[*count], title);

    (*count)++;
    printf("Book successfuly added!\n");

}

int sellingProcess(int isbns[], char titles[][50], int quantities[],int count){
    int isbn, soldBooks;
    printf("Enter the ISBN:");
    scanf("%d", &isbn);
    int found = 0;
    for(int i = 0; i < count; i++){
        if(isbns[i] == isbn){
            found = 1;
            printf("Enter the number of sold copies:");
            scanf("%d", &soldBooks);
            if(quantities[i] > soldBooks){
                quantities[i] -= soldBooks;
                printf("ISBN: %d | Title: %s | Updated Quantity: %d\n",isbn, titles[i], quantities[i]);
                break;
            }
            else{
                printf("Out of stock!\nx");
            }
        }
    }
    if(!found){
        printf("Invalid ISBN!");
    }
    return 0;
    
}

int lowStockReport(int isbns[],char titles[][50],int quantities[],float prices[],int count){
    int found = 0;
    for(int i = 0; i < count; i++){
        if(quantities[i] < 5){
            found = 1;
            printf("ISBN: %d | Title: %s | Price: %.2f | Quantitty: %d \n", isbns[i], titles[i], prices[i], quantities[i]);
        }
    }
    if(!found){
        printf("No book quantity below 5.");
    }
    return 0;
}

int main(){
    int isbns[100];
    char titles[100][50];
    float prices[100];
    int quantities[100];
    int count = 0;
    int choice;

    do{
        printf("---Inverty Control System---\n");
        printf("1.Add new book\n");
        printf("2.Selling Book\n");
        printf("3.Low stock report\n");
        printf("4. Exit\n");
        printf("Enter the choice:");
        scanf("%d", &choice);

        switch(choice){
            case 1:
                addNewBook(isbns, titles, prices, quantities, &count);
                break;
            case 2:
                sellingProcess(isbns, titles, quantities, count);
                break;
            case 3:
                lowStockReport(isbns, titles, quantities, prices, count);
                break;
            case 4:
                printf("Thank you for checking inventory!");
                return 0;
            default:
                printf("INVALID INPUT!!");
        }
    }while(true);
    
}