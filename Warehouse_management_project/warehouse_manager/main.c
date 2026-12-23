#include<stdio.h>
#include<stdlib.h>
#include<locale.h>
#include <unistd.h>
#include <string.h>
int CLIENTS_MENU();
int PRODUCTS_MENU();
int SALES_MENU();
int MAIN_MENU();
int list_clients();
int delete_client();
int create_client();
int update_client();
int search_client();
int list_products();
int search_product();
int create_product();
int delete_product();
int update_product();
int add_sale();
int list_sales();
int search_sale();
int sales_total();
int option;
struct clients
{
    char name[20];
    int tax_id;
    char address[30];
    int phone;
};
struct products
{
    char name[30];
    int id;
    int quantity;
    float price;
};
struct sales
{
    int tax_id;
    int id[20];
    int quantity[20];
    float price[20];
    float total[20];

};

int MAIN_MENU(){
    system("cls");

    printf("=============================================\n");
    printf("           Welcome to Aladdin's Bazaar :)    \n");
    printf("=============================================\n\n");
    printf("\n\n");

     printf("  MAIN MENU -------------------\n");
        printf("                                           \n");
        printf("      Clients     : 1                      \n");
        printf("      Products    : 2                      \n");
        printf("      Sales       : 3                      \n");
        printf("      Exit        : -1                     \n");
        printf("                                           \n");
        printf("Choose an option: ");
        scanf("%d",&option);
        switch(option){
            case 1:
            CLIENTS_MENU();break;
            case 2:
            PRODUCTS_MENU();break;
            case 3:
            SALES_MENU();break;
            default :
            return 0;
        }

}
int CLIENTS_MENU(){
    system("cls");
    printf("  CLIENTS MENU -------------------\n");
        printf("                                            \n");
        printf("      CREATE client        : 1              \n");
        printf("      LIST clients         : 2              \n");
        printf("      DELETE client        : 3              \n");
        printf("      Search client        : 4              \n");
        printf("      Update client        : 5              \n");
        printf("      Main menu            : -1             \n");
        printf("                                            \n");
        printf("Choose an option: ");
        scanf("%d",&option);
        switch(option){
            case 1:
            create_client();break;
            case 2:
            list_clients();break;
            case 3:
            delete_client();break;
            case 4:
            search_client();break;
            case 5:
            update_client();break;
            default :
            MAIN_MENU();break;
        }
}
int PRODUCTS_MENU(){
    system("cls");
     printf("  PRODUCTS MENU -------------------\n");
        printf("                                           \n");
        printf("      CREATE product   : 1                 \n");
        printf("      LIST products    : 2                 \n");
        printf("      SEARCH product   : 3                 \n");
        printf("      UPDATE product   : 4                 \n");
        printf("      DELETE product   : 5                 \n");
        printf("      Main menu        : -1                \n");
        printf("                                           \n");
        printf("Choose an option: ");
        scanf("%d",&option);
        switch(option){
            case 1:
            create_product();break;
            case 2:
            list_products();break;
            case 3:
            search_product();break;
            case 4:
            update_product();break;
            case 5:
            delete_product();break;
            default :
            MAIN_MENU();break;
        }
}
int SALES_MENU(){
    system("cls");
     printf("  SALES MENU -------------------\n");
        printf("                                           \n");
        printf("      add sale         : 1                 \n");
        printf("      list sales       : 2                 \n");
        printf("      search sale      : 3                 \n");
        printf("      sales total      : 4                 \n");
        printf("      main menu        : -1                \n");
        printf("                                           \n");
        printf("Choose an option: ");
        scanf("%d",&option);
        switch(option){
            case 1:
            add_sale();break;
            case 2:
            list_sales();break;
            case 3:
            search_sale();break;
            case 4:
            sales_total();break;
            default :
            MAIN_MENU();break;
        }
}

int main(){
setlocale(LC_ALL,"");
MAIN_MENU();
}

int create_client() {
    struct clients client;

    printf("Name: ");
    scanf("%s", client.name);
    printf("Tax ID: ");
    scanf("%d", &client.tax_id);
    printf("Address: ");
    scanf("%s", client.address);
    printf("Phone: ");
    scanf("%d", &client.phone);

    FILE *file = fopen("clients.txt", "a");

    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    fprintf(file, "Name: %s\n", client.name);
    fprintf(file, "TaxID: %d\n", client.tax_id);
    fprintf(file, "Address: %s\n", client.address);
    fprintf(file, "Phone: %d\n", client.phone);

    fclose(file);

    printf("Saved successfully.\n");

    return CLIENTS_MENU();
}

int list_clients() {
    int option;
    FILE *file = fopen("clients.txt", "r");

    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    struct clients read_client;
    while (fscanf(file, "Name: %s\nTaxID: %d\nAddress: %s\nPhone: %d\n",
            &read_client.name, &read_client.tax_id, &read_client.address, &read_client.phone) == 4) {

        printf("Name: %s\n", read_client.name);
        printf("Tax ID: %d\n", read_client.tax_id);
        printf("Address: %s\n", read_client.address);
        printf("Phone: %d\n", read_client.phone);
        printf("--------\n");
    }
    fclose(file);
    printf("Enter 1 to go back \n");
    scanf("%d",&option);
    if(option==1){
     return CLIENTS_MENU();
    }
}

int delete_client(){
    FILE *original_file = fopen("clients.txt", "r");

    if (original_file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    FILE *temp_file = fopen("clients_temp.txt", "w");

    if (temp_file == NULL) {
        printf("Error creating the temporary file.\n");
        fclose(original_file);
        return 1;
    }

    int tax_id_to_remove;
    printf("Enter the Tax ID to remove: ");
    scanf("%d", &tax_id_to_remove);

    struct clients current_client;

    int tax_id_found = 0;

    while (fscanf(original_file, "Name: %s\nTaxID: %d\nAddress: %s\nPhone: %d\n",
            &current_client.name, &current_client.tax_id, &current_client.address, &current_client.phone) == 4) {

        if (current_client.tax_id == tax_id_to_remove) {
            tax_id_found = 1;
            printf("Record with Tax ID %d removed.\n", tax_id_to_remove);
        } else {
            fprintf(temp_file, "Name: %s\n", current_client.name);
            fprintf(temp_file, "TaxID: %d\n", current_client.tax_id);
            fprintf(temp_file, "Address: %s\n", current_client.address);
            fprintf(temp_file, "Phone: %d\n", current_client.phone);
        }
    }

    fclose(original_file);
    fclose(temp_file);

    if (remove("clients.txt") != 0) {
        printf("Error removing the original file.\n");
        return 1;
    }
    if (rename("clients_temp.txt", "clients.txt") != 0) {
        printf("Error renaming the temporary file.\n");
        return 1;
    }

    return CLIENTS_MENU();
}

int search_client(){
    int option;
    FILE *file= fopen("clients.txt", "r");

    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    int tax_id_to_find;
    printf("Enter the Tax ID to search for: ");
    scanf("%d", &tax_id_to_find);

    struct clients current_client;

    int tax_id_found = 0;

    while (fscanf(file, "Name: %s\nTaxID: %d\nAddress: %s\nPhone: %d\n",
            &current_client.name, &current_client.tax_id, &current_client.address, &current_client.phone) == 4) {
        if (current_client.tax_id == tax_id_to_find) {
            tax_id_found = 1;
            printf("Name: %s\n", current_client.name);
            printf("Tax ID: %d\n", current_client.tax_id);
            printf("Address: %s\n", current_client.address);
            printf("Phone: %d\n", current_client.phone);
        }
      }
      if(tax_id_found==0){
        printf("\nTax ID not found\n");
      }
    fclose(file);
    printf("Enter 1 to go back \n");
    scanf("%d",&option);
    if(option==1){
        return CLIENTS_MENU();
    }
}

int update_client() {
    int option;
    int success;
    success = 0;
    FILE *file = fopen("clients.txt", "r");
    if (file == NULL) {
        printf("Error opening the file.\n");
        return 0;
    }

    int tax_id_to_find;
    printf("Enter the Tax ID to search for: ");
    scanf("%d", &tax_id_to_find);

    struct clients current_client;
    FILE *temp_file = fopen("clients_temp.txt", "w");
    if (temp_file == NULL) {
        printf("Error opening the file.\n");
        return 0;
    }
    while (fscanf(file, "Name: %s\nTaxID: %d\nAddress: %s\nPhone: %d\n",
        &current_client.name, &current_client.tax_id, &current_client.address, &current_client.phone) == 4) {
        if (current_client.tax_id == tax_id_to_find) {

            success = 1;
            printf("Enter the new name: ");
            scanf("%s", current_client.name);
            printf("Enter the new address: ");
            scanf("%s", &current_client.address);
            printf("Enter the new phone: ");
            scanf("%d", &current_client.phone);
        }

        fprintf(temp_file, "Name: %s\n", current_client.name);
        fprintf(temp_file, "TaxID: %d\n", current_client.tax_id);
        fprintf(temp_file, "Address: %s\n", current_client.address);
        fprintf(temp_file, "Phone: %d\n", current_client.phone);
    }

    fclose(file);
    fclose(temp_file);

    remove("clients.txt");
    rename("clients_temp.txt", "clients.txt");

    if(success == 1)
    {
        printf("\nClient updated successfully!\n");
    }
    else
    {
        printf("No client updated!\n");
    }

  printf("Enter 1 to go back: ");
  scanf("%d", &option);

   if(option == 1){
        return CLIENTS_MENU();
    }
}

int create_product(){

    struct products product;

    printf("Name: ");
    scanf("%s", &product.name);
    printf("ID: ");
    scanf("%d", &product.id);
    printf("Quantity: ");
    scanf("%d", &product.quantity);
    printf("Price: ");
    scanf("%f", &product.price);

    FILE *file = fopen("products.txt", "a");

    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    fprintf(file, "Name: %s\n", product.name);
    fprintf(file, "ID: %d\n", product.id);
    fprintf(file, "Quantity: %d\n", product.quantity);
    fprintf(file, "Price: %f\n", product.price);


    fclose(file);

    printf("Saved successfully.\n");

    return PRODUCTS_MENU();
}


int list_products() {
    int option;
    FILE *file = fopen("products.txt", "r");

    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    struct products product;
     while (fscanf(file, "Name: %s\nID: %d\nQuantity: %d\nPrice: %f\n",
                  &product.name, &product.id, &product.quantity, &product.price) == 4) {

        printf("Name: %s\n", product.name);
        printf("ID: %d\n", product.id);
        printf("Quantity: %d\n", product.quantity);
        printf("Price: %.2f\n", product.price);
        printf("--------\n");

    }
    fclose(file);
    printf("Enter 1 to go back \n");
    scanf("%d",&option);
    if(option==1){
     return PRODUCTS_MENU();
    }
}

int search_product(){
    int option;
    FILE *file= fopen("products.txt", "r");

    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    // ID to search for
    int id_to_find;
    printf("Enter the ID to search for: ");
    scanf("%d", &id_to_find);

    struct products current_product;

    int id_found = 0;

    while (fscanf(file, "Name: %s\nID: %d\nQuantity: %d\nPrice: %f\n",
                  &current_product.name, &current_product.id, &current_product.quantity, &current_product.price) == 4) {
        if (current_product.id == id_to_find) {
            id_found = 1;
            printf("\n\nName: %s\n", current_product.name);
            printf("ID: %d\n", current_product.id);
            printf("Quantity: %d\n", current_product.quantity);
            printf("Price: %.2f\n", current_product.price);
        }
    }

    fclose(file);

    if (id_found) {
        printf("Product found.\n");
    } else {
        printf("Product with ID %d not found.\n", id_to_find);
    }

    printf("Go back? Enter 1\n");
    scanf("%d", &option);

    if(option == 1){
        return PRODUCTS_MENU();
    }

    return 0;
}


int delete_product(){

    FILE *original_file = fopen("products.txt", "r");

    if (original_file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    FILE *temp_file = fopen("products_temp.txt", "w");

    if (temp_file == NULL) {
        printf("Error creating the temporary file.\n");
        fclose(original_file);
        return 1;
    }

    int id_to_remove;
    printf("Enter the ID to remove: ");
    scanf("%d", &id_to_remove);

    struct products current_product;

    int id_found = 0;

    while (fscanf(original_file, "Name: %s\nID: %d\nQuantity: %d\nPrice: %f\n",
                  &current_product.name, &current_product.id, &current_product.quantity, &current_product.price) == 4) {

        if (current_product.id == id_to_remove) {
            id_found = 1;
            printf("Record with ID %d removed.\n", id_to_remove);
        } else {
            fprintf(temp_file, "Name: %s\n", current_product.name);
            fprintf(temp_file, "ID: %d\n", current_product.id);
            fprintf(temp_file, "Quantity: %d\n", current_product.quantity);
            fprintf(temp_file, "Price: %f\n", current_product.price);
        }
    }

    fclose(original_file);
    fclose(temp_file);

    if (remove("products.txt") != 0) {

        printf("Error removing the original file.\n");
        return 1;
    }
    if (rename("products_temp.txt", "products.txt") != 0) {
        printf("Error renaming the temporary file.\n");
        return 1;
    }

    return PRODUCTS_MENU();
}

 int update_product() {
    int option;
    int success = 0;
    FILE *file = fopen("products.txt", "r");
    if (file == NULL) {
        printf("Error opening the file.\n");
        return 0;
    }

    int id_to_find;
    printf("Enter the ID to search for: ");
    scanf("%d", &id_to_find);

    struct products current_product;
    FILE *temp_file = fopen("products_temp.txt", "w");
    if (temp_file == NULL) {
        printf("Error opening the file.\n");
        return 0;
    }
    while (fscanf(file, "Name: %s\nID: %d\nQuantity: %d\nPrice: %f\n",
        &current_product.name, &current_product.id, &current_product.quantity, &current_product.price) == 4) {
        if (current_product.id == id_to_find) {
            success = 1;
            printf("Enter the new name: ");
            scanf("%s", current_product.name);
            printf("Enter the new quantity: ");
            scanf("%d", &current_product.quantity);
            printf("Enter the new price: ");
            scanf("%f", &current_product.price);
        }
    fprintf(temp_file, "Name: %s\n", current_product.name);
    fprintf(temp_file, "ID: %d\n", current_product.id);
    fprintf(temp_file, "Quantity: %d\n", current_product.quantity);
    fprintf(temp_file, "Price: %f\n", current_product.price);

    }

    fclose(file);
    fclose(temp_file);

    remove("products.txt");
    rename("products_temp.txt", "products.txt");


    if(success == 1)
    {
        printf("Product updated successfully!\n");
    }
    else
    {
        printf("No product updated!\n");
    }

  printf("Enter 1 to go back: ");
  scanf("%d", &option);

   if(option == 1){
        return PRODUCTS_MENU();
    }
 }


int add_sale(){
    int i,v;

    int tax_ids[100], count;
    int tax_id_exists = 0;

    count=0;
    struct clients client;
    FILE *clients_file = fopen("clients.txt", "r");
    if (clients_file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }
    struct clients read_client;
    while (fscanf(clients_file, "Name: %s\nTaxID: %d\nAddress: %s\nPhone: %d\n",
            read_client.name, &read_client.tax_id, read_client.address, &read_client.phone) == 4) {

        printf("Name: %s\n", read_client.name);
        printf("Tax ID: %d\n", read_client.tax_id);
        printf("Phone: %d\n", read_client.phone);
        printf("--------\n");
        tax_ids[count] = read_client.tax_id;
        count += 1;
    }
    fclose(clients_file);
    struct sales sale;
    printf("Enter the Tax ID of the client for this sale: \n ");
    scanf("%d",&sale.tax_id);
    system("cls");

    for (i = 0; i < count; i++) {
        if (sale.tax_id == tax_ids[i]) {
            tax_id_exists = 1;
            break;
        }
    }

    if (tax_id_exists == 1) {
        printf("Tax ID found.\n");

    } else {
        printf("Tax ID not found.\n");
        sleep(4);
        return SALES_MENU();
    }

    printf("\n\n All products \n \n");

    int option_2;
    do{

        printf("\n\n****All products****\n\n");
        struct products product[100];
        FILE *products_file = fopen("products.txt", "r");

        if (products_file == NULL) {
            printf("Error opening the file.\n");
            return 1;
        }

        int product_count=0;
        while (fscanf(products_file, "Name: %s\nID: %d\nQuantity: %d\nPrice: %f\n",
                product[product_count].name, &product[product_count].id, &product[product_count].quantity, &product[product_count].price) == 4) {

            if(product[product_count].quantity != 0)
            {
                printf("Name: %s\n", product[product_count].name);
                printf("ID: %d\n", product[product_count].id);
                printf("Quantity: %d\n", product[product_count].quantity);
                printf("Price: %.2f\n", product[product_count].price);
                printf("--------\n");
                product_count++;
            }

        }

        fclose(products_file);
        int id;
        int id_found=0;
        int quantity;
        int quantity_available=0;

        int nv=0;
        printf("Enter the ID of the product \n");
        scanf("%d",&id);
        for(int j=0;j<product_count;j++){
            if(id==product[j].id){
                id_found=1;
                printf("\nEnter the quantity: ");
                scanf("%d", &quantity);
                if (quantity > product[j].quantity) {

                    printf("Not enough stock\n");
                    sleep(5);
                    return SALES_MENU();
                }
                else{
                    quantity_available = 1;
                    sale.id[nv]=id;
                    sale.price[nv] = product[j].price;
                    sale.total[nv] = product[j].price * quantity;
                    sale.quantity[nv] = quantity;
                    product[j].quantity -= quantity;
                }

            }
        }

    if(id_found==0){
        printf("ID not found\n");
        sleep(5);
        return SALES_MENU();

    }

    if(quantity_available==1){
        printf("\nStock available\n");

    }

//sale.total[nv] = (sale.price[nv] * sale.quantity[nv]);
//for(j=0;j<20;j++){
    printf("Tax ID: %d\n",sale.tax_id);
    printf("ID: %d\n", sale.id[nv]);
    printf("Quantity: %d\n", sale.quantity[nv]);
    printf("Price: %.2f\n", sale.price[nv]);
    printf("Total: %.2f\n", sale.total[nv]);

    sleep(5);
//}
    FILE *sales_file = fopen("sales.txt", "a");
    if (sales_file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    fprintf(sales_file, "TaxID: %d\n", sale.tax_id);
    fprintf(sales_file, "ID: %d\n", sale.id[nv]);
    fprintf(sales_file, "Quantity: %d\n", sale.quantity[nv]);
    fprintf(sales_file, "Price: %f\n", sale.price[nv]);
    fprintf(sales_file, "Total: %f\n", sale.total[nv]);

    fclose(sales_file);

    //printf("Add more sales? Enter 2\n");
    //scanf("%d", &option);

    int option;
    FILE *file = fopen("products.txt", "r");
    if (file == NULL) {
        printf("Error opening the file.\n");
        return 0;
    }

    struct products current_product;

    FILE *temp_file = fopen("products_temp.txt", "w");
    if (temp_file == NULL) {
        printf("Error opening the file.\n");
        return 0;
    }

    while (fscanf(file, "Name: %s\nID: %d\nQuantity: %d\nPrice: %f\n",
        &current_product.name, &current_product.id, &current_product.quantity, &current_product.price) == 4) {

        if (current_product.id == id) {

            for(int j=0;j<product_count;j++){
                if(id==product[j].id){

                    fprintf(temp_file, "Name: %s\n", current_product.name);
                    fprintf(temp_file, "ID: %d\n", id);
                    fprintf(temp_file, "Quantity: %d\n", product[j].quantity);
                    fprintf(temp_file, "Price: %f\n", current_product.price);
                }

            }
        }
        else{
            fprintf(temp_file, "Name: %s\n", current_product.name);
            fprintf(temp_file, "ID: %d\n", current_product.id);
            fprintf(temp_file, "Quantity: %d\n", current_product.quantity);
            fprintf(temp_file, "Price: %f\n", current_product.price);

        }

    }

    fclose(file);
    fclose(temp_file);

    remove("products.txt");
    rename("products_temp.txt", "products.txt");
    printf("\nSale added successfully!\n");

    printf("Enter 2 to add more sales: ");
    scanf("%d", &option_2);

    system("cls");
    }while(option_2 == 2);

    printf("Enter 1 to return to the menu:\n");
    scanf("%d", &option);
    if(option==1){
        return SALES_MENU();
    }

}

int list_sales() {
    int option;
    FILE *file = fopen("sales.txt", "r");

    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    struct sales sale;

    while (fscanf(file, "TaxID: %d\nID: %d\nQuantity: %d\nPrice: %f\nTotal: %f\n",
                  &sale.tax_id, &sale.id[0], &sale.quantity[0], &sale.price[0], &sale.total[0]) == 5) {

        printf("Tax ID: %d\n", sale.tax_id);
        printf("ID: %d\n", sale.id[0]);
        printf("Quantity: %d\n", sale.quantity[0]);
        printf("Price: %.2f\n", sale.price[0]);
        printf("Total: %.2f\n", sale.total[0]);
        printf("--------\n");

    }
    fclose(file);
    printf("Enter 1 to go back \n");
    scanf("%d",&option);
    if(option==1){
     return SALES_MENU();
    }
}

int search_sale(){
    int option;
    FILE *file= fopen("sales.txt", "r");

    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1;
    }

    int tax_id_to_find;
    printf("Enter the Tax ID to search for: ");
    scanf("%d", &tax_id_to_find);

    struct sales sale;

    int tax_id_found = 0;

    while (fscanf(file, "TaxID: %d\nID: %d\nQuantity: %d\nPrice: %f\nTotal: %f\n",
                  &sale.tax_id, &sale.id[0], &sale.quantity[0], &sale.price[0], &sale.total[0]) == 5) {

        if (sale.tax_id == tax_id_to_find) {
            tax_id_found = 1;
            printf("Tax ID: %d\n", sale.tax_id);
            printf("ID: %d\n", sale.id[0]);
            printf("Quantity: %d\n", sale.quantity[0]);
            //printf("Price: %.2f\n", sale.price[0]);
            printf("Total: %.2f\n", sale.total[0]);
            printf("--------\n");
        }
    }

    if(tax_id_found==0){
    printf("\nTax ID not found\n");
    }

    fclose(file);
    printf("Enter 1 to go back \n");
    scanf("%d",&option);
    if(option==1){
        return SALES_MENU();
    }
}

int sales_total(){
    int option;
    float total_sold = 0;
    int search_type;
    FILE *file= fopen("sales.txt", "r");

    printf("\nSearch type:\n\nSales total by Tax ID: 1\n\nSales total: 2\n\n");
    scanf("%d",&search_type);

    if (file == NULL) {
        printf("Error opening the file.\n");
        return 1; /*Exit with an error code*/
    }

    struct sales sale;
    int tax_id_to_find;
    if(search_type == 1)
    {

        printf("Enter the Tax ID to search for: ");
        scanf("%d", &tax_id_to_find);

        int tax_id_found = 0;

        while (fscanf(file, "TaxID: %d\nID: %d\nQuantity: %d\nPrice: %f\nTotal: %f\n",
                      &sale.tax_id, &sale.id[0], &sale.quantity[0], &sale.price[0], &sale.total[0]) == 5) {

            if (sale.tax_id == tax_id_to_find) {

                tax_id_found = 1;
                total_sold += sale.total[0];
            }
        }

        if(tax_id_found==0){
            printf("\nTax ID not found, please try again\n");
            return sales_total();
        }
    }
    else if(search_type == 2){

        while (fscanf(file, "TaxID: %d\nID: %d\nQuantity: %d\nPrice: %f\nTotal: %f\n",
                      &sale.tax_id, &sale.id[0], &sale.quantity[0], &sale.price[0], &sale.total[0]) == 5) {

            total_sold += sale.total[0];
        }
    }
    else{
        return sales_total();
    }

    if(search_type == 1)
    {
        printf("\nStore sales total for Tax ID %d: %.2f\n\n", tax_id_to_find, total_sold);
    }
    else
    {
        printf("\nStore sales total: %.2f\n\n", total_sold);
    }

    fclose(file);
    printf("Enter 1 to go back \n");
    scanf("%d",&option);
    if(option==1){
        return SALES_MENU();
    }
}
