#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define DATA_FILE "data/products.txt"

typedef struct {
    int id;
    char name[50];
    char category[30];
    double price;
    int soldCount;
} Product;

// Прототипүүд (Шаардлага 2)
int loadProducts(Product list[]);
void saveProducts(const Product list[], int count);
void showMenu(void);
void listProducts(const Product list[], int count);
void addProduct(Product list[], int *count);
void searchByName(const Product list[], int count);
void sortBySold(Product list[], int count);
void sellProduct(Product list[], int count);
double calcTotalRevenueRec(const Product list[], int n);
int readIntSafe(const char *prompt, int minVal, int maxVal);
double readDoubleSafe(const char *prompt, double minVal);

int main(void) {
    Product items[MAX_ITEMS];
    int count = loadProducts(items);
    int choice;

    do {
        showMenu();
        choice = readIntSafe("Songolt oruulna uu (0-6): ", 0, 6);
        switch (choice) {
            case 1: listProducts(items, count); break;
            case 2: addProduct(items, &count); break;
            case 3: sellProduct(items, count); break;
            case 4: searchByName(items, count); break;
            case 5: sortBySold(items, count); break;
            case 6:
                printf("\nNiit borluulaltiin orlogo (rekurs): %.2f tugrug\n",
                       calcTotalRevenueRec(items, count));
                break;
            case 0:
                saveProducts(items, count);
                printf("Ogogdol hadgalagdlaa. Bayartai!\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

void showMenu(void) {
    printf("\n=== ULAANBAATAR BREW - COFFEE SHOP POS ===\n");
    printf("1. Buteegdehuunii jagsaalt harah\n");
    printf("2. Shine buteegdehuun nemeh\n");
    printf("3. Zahialga avah (Borluulalt hiih)\n");
    printf("4. Nereer haih\n");
    printf("5. Zaragdsan toogoor erembeleh (Ih -> Baga)\n");
    printf("6. Niit orlogo tootsoh (Rekursiv funkts)\n");
    printf("0. Hadgalaad garah\n");
}

int readIntSafe(const char *prompt, int minVal, int maxVal) {
    int val;
    char ch;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d%c", &val, &ch) == 2 && ch == '\n') {
            if (val >= minVal && val <= maxVal) return val;
        } else {
            while (getchar() != '\n');
        }
        printf("Aldaa: %d-%d hoorond zov too oruulna uu!\n", minVal, maxVal);
    }
}

double readDoubleSafe(const char *prompt, double minVal) {
    double val;
    char ch;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf%c", &val, &ch) == 2 && ch == '\n') {
            if (val >= minVal) return val;
        } else {
            while (getchar() != '\n');
        }
        printf("Aldaa: %.2f-ees ih zov dun oruulna uu!\n", minVal);
    }
}

int loadProducts(Product list[]) {
    FILE *fp = fopen(DATA_FILE, "r");
    int count = 0;
    if (!fp) return 0;

    while (count < MAX_ITEMS &&
           fscanf(fp, "%d|%49[^|]|%29[^|]|%lf|%d\n",
                  &list[count].id, list[count].name,
                  list[count].category, &list[count].price,
                  &list[count].soldCount) == 5) {
        count++;
    }
    fclose(fp);
    return count;
}

void saveProducts(const Product list[], int count) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (!fp) {
        printf("File hadgalahad aldaa garlaa!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%.2f|%d\n",
                list[i].id, list[i].name, list[i].category,
                list[i].price, list[i].soldCount);
    }
    fclose(fp);
}

void listProducts(const Product list[], int count) {
    if (count == 0) {
        printf("Burtgeltei buteegdehuun baihgui baina.\n");
        return;
    }
    printf("\n%-4s %-20s %-15s %10s %8s\n", "ID", "Ner", "Angilal", "Une", "Zaragdsan");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-4d %-20s %-15s %10.2f %8d\n",
               list[i].id, list[i].name, list[i].category,
               list[i].price, list[i].soldCount);
    }
}

void addProduct(Product list[], int *count) {
    if (*count >= MAX_ITEMS) {
        printf("Aguulah duursen baina!\n");
        return;
    }
    Product p;
    p.id = (*count == 0) ? 101 : list[*count - 1].id + 1;

    printf("Buteegdehuunii ner: ");
    fgets(p.name, sizeof(p.name), stdin);
    p.name[strcspn(p.name, "\n")] = '\0';

    if (strlen(p.name) == 0) {
        strcpy(p.name, "Nergui Buteegdehuun");
    }

    printf("Angilal (Kofe/Undaa/Amttan): ");
    fgets(p.category, sizeof(p.category), stdin);
    p.category[strcspn(p.category, "\n")] = '\0';

    p.price = readDoubleSafe("Negj une (tugrug): ", 100.0);
    p.soldCount = 0;

    list[*count] = p;
    (*count)++;
    printf("'%s' (ID: %d) amjilttai nemegdlee.\n", p.name, p.id);
}

void sellProduct(Product list[], int count) {
    if (count == 0) {
        printf("Borluulah buteegdehuun alga.\n");
        return;
    }
    listProducts(list, count);
    int id = readIntSafe("Zahialah buteegdehuunii ID: ", 100, 9999);
    int qty = readIntSafe("Too shirheg: ", 1, 100);

    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            list[i].soldCount += qty;
            printf("Zahialga burtgegdlee! Niit dun: %.2f tugrug\n", list[i].price * qty);
            return;
        }
    }
    printf("Iim ID-tai buteegdehuun oldsongui.\n");
}

void searchByName(const Product list[], int count) {
    char query[50];
    int found = 0;
    printf("Haih buteegdehuunii ner: ");
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = '\0';

    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].name, query) == 0 || strstr(list[i].name, query) != NULL) {
            printf("Oldloo -> ID: %d | %s (%s) | %.2f tug | Zaragdsan: %d\n",
                   list[i].id, list[i].name, list[i].category,
                   list[i].price, list[i].soldCount);
            found = 1;
        }
    }
    if (!found) {
        printf("'%s' nertei buteegdehuun oldsongui.\n", query);
    }
}

void sortBySold(Product list[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (list[j].soldCount < list[j + 1].soldCount) {
                Product temp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = temp;
            }
        }
    }
    printf("Zaragdsan toogoor (Ih -> Baga) eremblegdlee:\n");
    listProducts(list, count);
}

double calcTotalRevenueRec(const Product list[], int n) {
    if (n <= 0) return 0.0;
    return (list[n - 1].price * list[n - 1].soldCount) + calcTotalRevenueRec(list, n - 1);
}
