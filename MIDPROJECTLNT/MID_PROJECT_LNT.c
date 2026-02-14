#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item {
    int id;
    char name[50];
    int price;
    int quantity;
};

struct Item mainStorage[100];
int mainCount = 0;

struct Item queue[100];
int front = 0;
int rear = -1;

struct Item stack[100];
int top = -1;

void loadFile() {
    FILE *fp = fopen("TOKO.txt", "r");

if (fp == NULL) {
    printf("Tidak bisa buka file\n");
    return;
}

printf("File ditemukan!\n");
    while (fscanf(fp, "%d %s %d %d",
                  &mainStorage[mainCount].id,
                  mainStorage[mainCount].name,
                  &mainStorage[mainCount].price,
                  &mainStorage[mainCount].quantity) == 4) {

        printf("Loaded: %d %s\n",
               mainStorage[mainCount].id,
               mainStorage[mainCount].name);

        mainCount++;
    }

    fclose(fp);
}

void saveFile() {
    FILE *fp = fopen("TOKO.txt", "w");
    for (int i = 0; i < mainCount; i++) {
        fprintf(fp, "%d %s %d %d\n",
                mainStorage[i].id,
                mainStorage[i].name,
                mainStorage[i].price,
                mainStorage[i].quantity);
    }
    fclose(fp);
}

void addQueue() {
    if (rear == 99) {
        printf("Queue Full!\n");
        return;
    }

    rear++;

    printf("Input ID: ");
    scanf("%d", &queue[rear].id);

    printf("Input Name: ");
    scanf("%s", queue[rear].name);

    printf("Input Price: ");
    scanf("%d", &queue[rear].price);

    printf("Input Quantity: ");
    scanf("%d", &queue[rear].quantity);

    printf("Data masuk ke Queue!\n");
}

void processQueue() {
    if (front > rear) {
        printf("Queue kosong!\n");
        return;
    }

    mainStorage[mainCount] = queue[front];
    mainCount++;
    front++;

    printf("Data berhasil dipindahkan ke Main Storage!\n");
}

void deleteItem() {
    if (mainCount == 0) {
        printf("Data kosong!\n");
        return;
    }

    int id;
    printf("Input ID yang ingin dihapus: ");
    scanf("%d", &id);

    for (int i = 0; i < mainCount; i++) {
        if (mainStorage[i].id == id) {

            top++;
            stack[top] = mainStorage[i];

            for (int j = i; j < mainCount - 1; j++) {
                mainStorage[j] = mainStorage[j + 1];
            }

            mainCount--;
            printf("Data dihapus dan masuk ke Stack!\n");
            return;
        }
    }

    printf("ID tidak ditemukan!\n");
}

void restoreItem() {
    if (top == -1) {
        printf("Stack kosong!\n");
        return;
    }

    mainStorage[mainCount] = stack[top];
    mainCount++;
    top--;

    printf("Data berhasil direstore!\n");
}

void bubbleSortAsc() {
    for (int i = 0; i < mainCount - 1; i++) {
        for (int j = 0; j < mainCount - i - 1; j++) {
            if (mainStorage[j].id > mainStorage[j + 1].id) {
                struct Item temp = mainStorage[j];
                mainStorage[j] = mainStorage[j + 1];
                mainStorage[j + 1] = temp;
            }
        }
    }
}

void bubbleSortDesc() {
    for (int i = 0; i < mainCount - 1; i++) {
        for (int j = 0; j < mainCount - i - 1; j++) {
            if (mainStorage[j].id < mainStorage[j + 1].id) {
                struct Item temp = mainStorage[j];
                mainStorage[j] = mainStorage[j + 1];
                mainStorage[j + 1] = temp;
            }
        }
    }
}

int binarySearch(int id) {
    int left = 0;
    int right = mainCount - 1;

    while (left <= right) {
        int mid = (left + right) / 2;

        if (mainStorage[mid].id == id)
            return mid;
        else if (mainStorage[mid].id < id)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

void searchEdit() {
    if (mainCount == 0) {
        printf("Data kosong!\n");
        return;
    }

    bubbleSortAsc();

    int id;
    printf("Input ID yang dicari: ");
    scanf("%d", &id);

    int index = binarySearch(id);

    if (index == -1) {
        printf("Data tidak ditemukan!\n");
    } else {
        printf("Input harga baru: ");
        scanf("%d", &mainStorage[index].price);
        printf("Input quantity baru: ");
        scanf("%d", &mainStorage[index].quantity);
        printf("Data berhasil diupdate!\n");
    }
}

int totalValue(int index) {
    if (index == mainCount)
        return 0;

    return (mainStorage[index].price * mainStorage[index].quantity)
           + totalValue(index + 1);
}

void viewAll() {
    if (mainCount == 0) {
        printf("Data kosong!\n");
        return;
    }

    int choice;
    printf("1. Ascending\n2. Descending\nChoice: ");
    scanf("%d", &choice);

    if (choice == 1)
        bubbleSortAsc();
    else
        bubbleSortDesc();

    printf("\nID\tName\tPrice\tQty\n");

    for (int i = 0; i < mainCount; i++) {
        printf("%d\t%s\t%d\t%d\n",
               mainStorage[i].id,
               mainStorage[i].name,
               mainStorage[i].price,
               mainStorage[i].quantity);
    }
}

int main() {

    loadFile();

    int menu;

    do {
        printf("\n=== INVENTORY SYSTEM ===\n");
        printf("1. Add Item (Queue)\n");
        printf("2. Process Item\n");
        printf("3. View All\n");
        printf("4. Search & Edit\n");
        printf("5. Delete Item\n");
        printf("6. Restore Item\n");
        printf("7. Summary\n");
        printf("8. Exit\n");
        printf("Choice: ");
        scanf("%d", &menu);

        switch (menu) {
            case 1: addQueue(); break;
            case 2: processQueue(); break;
            case 3: viewAll(); break;
            case 4: searchEdit(); break;
            case 5: deleteItem(); break;
            case 6: restoreItem(); break;
            case 7:
                printf("Total Value: %d\n", totalValue(0));
                break;
            case 8:
                saveFile();
                printf("Data saved. Goodbye!\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while (menu != 8);

    return 0;
}
