#include <stdio.h>
#include <string.h>

int customerInfo(char name[], char cnicNumber[]){
    getchar();
    printf("Enter your name:");
    fgets(name, 30, stdin);
    name[strcspn(name, "\n")] = '\0';
    
    printf("Enter your CNIC number:");
    fgets(cnicNumber, 14, stdin);
    cnicNumber[strcspn(cnicNumber, "\n")] = '\0';

    printf("%s \t %s\n", name, cnicNumber);
    printf("Customer Info Saved!\n");
    return 0;
}

int inventoryDisplay(int product[], int quantity[], int price[]){
    
    printf("%-10s %-20s %-20s\n", "Product","Quantity in stock", "Price per product");
    printf("==================================================\n");
    for(int i = 0; i < 4 ; i++){
        printf("%-10d %-20d %-20d\n", product[i], quantity[i], price[i]);
    }
    return 0;
}

int itemPurchase(int product[],int quantity[], int cartitem[], int cartqty[], int *cartcounter){
    int item, qty, found = 0;
    printf("Enter the item number:");
    scanf("%d", &item);
    printf("Enter the quantity:");
    scanf("%d", &qty);
    for(int i = 0; i<4; i++){
        if(item == product[i]){
            found = 1;
            if(qty <= quantity[i]){
                cartitem[*cartcounter] = item;
                cartqty[*cartcounter] = qty;
                (*cartcounter)++;
                quantity[i] -= qty;
                printf("Item successfuly added to the cart!\n");
            }            
            else{
                printf("Insufficient quantity!\n");
            }
        }
    }
    if(!found){
        printf("Invalid item number!\n");
    }
    return 0;
}

int billing(int product[], int price[], int cartitem[], int cartqty[], int cartcounter, int totalBill[], int discountBill[], int *billCounter){
    int total = 0;
    char promo[10];
    double discount;
    int found = 0;
    printf("Items in your cart:\n");
    printf("%-18s %-18s %-18s\n", "Product", "Quantity", "Total");
    printf("------------------------------------------------------------\n");
    for(int i = 0; i < cartcounter ; i++){
        for(int j = 0; j < 4; j++){
            if(cartitem[i] == product[j]){
                total += cartqty[i] * price[j];
                printf("%-18d %-18d %-18d\n",product[j], cartqty[i], total); 
            }
        }
    }
    printf("Total Bill: %d\n", total);
    printf("Do you have a promo code?(Enter 1 for yes and 0 for no):");
    scanf("%d", &found);
    totalBill[*billCounter] = total;
    if(found){
        printf("Enter promo code for discount?:"); // Promo code: (EID2025)
        getchar();
        fgets(promo, 10, stdin);
        promo[strcspn(promo, "\n")] = '\0';

        if(strcmp(promo, "EID2025") == 0){
            discount = total * 0.25;
            total -= discount;
            printf("Promo applied! you saved %.2lf\n", discount);
            printf("Discount Bill: %d\n", total);
            discountBill[*billCounter] = total;
            
        }
    }


    return 0;
}
void invoices(char name[], char cnicNumber[], int totalBill[], int discountBill[], int billcounter){
    printf("\n============== FINAL INVOICE ==============\n");
    printf("Customer name: %s\n", name);
    printf("Customer CNIC number: %s\n", cnicNumber);
    printf("Total Bill: %d\n", totalBill[billcounter]);
    printf("Discount Bill: %d\n", discountBill[billcounter]);
}

int main(){
    char name[30];
    char cnicNumber[14];
    int product[4] = {1, 2, 3, 4};
    int quantity[4] = {50, 10, 20, 8};
    int price[4] = {100, 200, 300, 150};
    int cartitem[10], cartqty[10], cartcounter = 0, choice;
    int totalBill[10], discountBill[10], billCounter = 0;
    do{
        printf("<-----------------Inventory Management System-------------->\n");
        printf("1. User Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add to cart items\n");
        printf("4. Total Pricing\n");
        printf("5. Customer Invoices\n");
        printf("6. Exit\n");
        printf("Enter choice:");
        scanf("%d", &choice);
        switch(choice){
            case 1:
                customerInfo(name, cnicNumber);
                break;
            case 2:
                inventoryDisplay(product, quantity, price);
                break;
            case 3:
                itemPurchase(product, quantity, cartitem, cartqty, &cartcounter);
                break;
            case 4:
                billing(product, price, cartitem, cartqty, cartcounter, totalBill, discountBill, &billCounter);  
                break;
            case 5:
                invoices(name, cnicNumber, totalBill, discountBill, billCounter);
                break;
            case 6:
                printf("System sucessfully exited!");
                break;
            default:
                printf("Invalid input!");
        }
    }while(choice != 6);

    return 0;
}