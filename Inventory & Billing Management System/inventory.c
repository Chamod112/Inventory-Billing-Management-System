#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product {
    int id;
    char name[30];
    int quantity;
    float price;
};

void addProduct();
void viewProducts();
void billing();

int main() {
    int choice;

    do {
        printf("\n== INVENTORY MANAGEMENT SYSTEM ==\n");
        printf("1. Add Product\n");
        printf("2. View Products\n");
        printf("3. Create Bill\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addProduct(); break;
            case 2: viewProducts(); break;
            case 3: billing(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}

void addProduct() {
    struct Product p;
    FILE *fp = fopen("products.dat", "ab");

    printf("Product ID: ");
    scanf("%d", &p.id);
    printf("Product Name: ");
    scanf("%s", p.name);
    printf("Quantity: ");
    scanf("%d", &p.quantity);
    printf("Price: ");
    scanf("%f", &p.price);

    fwrite(&p, sizeof(p), 1, fp);
    fclose(fp);

    printf("Product added successfully!\n");
}

void viewProducts() {
    struct Product p;
    FILE *fp = fopen("products.dat", "rb");

    if (fp == NULL) {
        printf("No products found.\n");
        return;
    }

    printf("\nID\tName\tQty\tPrice\n");
    while (fread(&p, sizeof(p), 1, fp)) {
        printf("%d\t%s\t%d\t%.2f\n", p.id, p.name, p.quantity, p.price);
    }

    fclose(fp);
}

void billing() {
    struct Product p;
    int id, qty;
    float total = 0;
    FILE *fp = fopen("products.dat", "rb");

    if (fp == NULL) {
        printf("No products available.\n");
        return;
    }

    printf("Enter Product ID: ");
    scanf("%d", &id);
    printf("Enter Quantity: ");
    scanf("%d", &qty);

    while (fread(&p, sizeof(p), 1, fp)) {
        if (p.id == id && p.quantity >= qty) {
            total = qty * p.price;
            printf("Total Bill: Rs %.2f\n", total);
            fclose(fp);
            return;
        }
    }

    printf("Product not found or insufficient stock.\n");
    fclose(fp);
}

