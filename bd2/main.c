#include <stdio.h>
#include <string.h>

typedef struct {
    char housename[100];
    char address[100];
    int visitday;
    int guests;
} House;

void add_house(House houses[], int *n);
void show_houses(House houses[], int n);
void search_house(House houses[], int n);
void sort_by_day(House houses[], int n);
int sum_guests(House houses[], int idx, int n);
void calc_food(House houses[], int n, int *buuzper);
void load_data(House houses[], int *n);
void save_data(House houses[], int n);

int main(void) {
    House houses[100];
    int n = 0, choice = -1, buuzper = 5, c;
    load_data(houses, &n);
    while (choice != 0) {
        printf("\n1.Айл бүртгэх 2.Жагсаалт харах 3.Хайх 4.Эрэмбэлэх 5.Хүнс тооцох 0.Гарах\n");
        printf("Сонголт: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            choice = -1;
        }
        switch (choice) {
            case 1: add_house(houses, &n); break;
            case 2: show_houses(houses, n); break;
            case 3: search_house(houses, n); break;
            case 4: sort_by_day(houses, n); break;
            case 5: calc_food(houses, n, &buuzper); break;
            case 0: save_data(houses, n); printf("Хадгалж гарлаа.\n"); break;
        }
        if(choice < 0 || choice > 5) { 
            printf("Буруу утга оруулсан байна!\n");
        }
    }
    return 0;
}

void add_house(House houses[], int *n) {
    if (*n >= 100) { printf("Дүүрсэн байна.\n"); return; }
    printf("Нэр: "); 
    fgets(h.housename, sizeof(h.housename), stdin);
    h.housename[strcspn(h.housename, "\n")] = '\0';
    printf("Хаяг: ");
   fgets(h.address, sizeof(h.address), stdin);
    h.address[strcspn(h.address, "\n")] = '\0';
    printf("Өдөр: "); 
   while (scanf("%d", &houses[*n].visitday) != 1 || houses[*n].visitday <= 0) {
    printf("Буруу утга! Өдөр: ");
    }
    printf("Зочид: ");
    while (scanf("%d", &houses[*n].guests) != 1 || houses[*n].guests < 0) {
    printf("Буруу утга! Зочид: ");
    }
    (*n)++;
    printf("Бүртгэгдлээ.\n");
}

void show_houses(const House houses[], int n) {
    if (n == 0) { printf("Айл байхгүй.\n"); return; }
    printf("Нэр | Хаяг | Өдөр | Зочид\n");
    for (int i = 0; i < n; i++)
        printf("%s | %s | %d | %d\n", houses[i].housename, houses[i].address, houses[i].visitday, houses[i].guests);
}

void search_house(const House houses[], int n) {
    char name[100]; int found = 0;
    printf("Хайх нэр: "); scanf(" %99[^\n]", name);
    for (int i = 0; i < n; i++) {
       if (strcmp(houses[i].housename, name) == 0)  {
            printf("%s | %s | %d | %d\n", houses[i].housename, houses[i].address, houses[i].visitday, houses[i].guests);
            found = 1;
        }
    }
    if (found==0) printf("Олдсонгүй.\n");
}

void sort_by_day(House houses[], int n) {
    House t;
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (houses[j].visitday > houses[j + 1].visitday) {
                t = houses[j]; houses[j] = houses[j + 1]; houses[j + 1] = t;
            }
    show_houses(houses, n);
}

int sum_guests(const House houses[], int idx, int n) {
    if (idx >= n) return 0;
    return houses[idx].guests + sum_guests(houses, idx + 1, n);
}

void calc_food(const House houses[], int n, int *buuzper) {
    if (n == 0) { printf("Айл байхгүй.\n"); return; }
    printf("1 хүнд ногдох бууз (buuzper): ");
    scanf("%d", buuzper);
    if (*buuzper < 0) *buuzper = 0;
    int total = sum_guests(houses, 0, n);
    int total_buuz = total*(*buuzper);
    double meat_kg = total_buuz * 0.02;
    double flour_kg = total_buuz * 0.015;
    printf("Нийт зочид: %d | Бууз: %d ш | Мах: %.2f кг | Гурил: %.2f кг\n", total, total_buuz, meat_kg, flour_kg);
}

void save_data(const House houses[], int n) {
    FILE *fp = fopen("data/houses.txt", "w");
    if (!fp) { printf("Файл хадгалж чадсангүй.\n"); return; }
    for (int i = 0; i < n; i++)
        fprintf(fp, "%s\t%s\t%d\t%d\n", houses[i].housename, houses[i].address, houses[i].visitday, houses[i].guests);
    fclose(fp);
}

void load_data(House houses[], int *n) {
    FILE *fp = fopen("data/houses.txt", "r");
    int c = 0;
    if (fp==0) { *n = 0; return; }
    while (c < 100 && fscanf(fp, " %99[^\t]\t%99[^\t]\t%d\t%d",
           houses[c].housename, houses[c].address, &houses[c].visitday, &houses[c].guests) == 4) c++;
    *n = c;
    fclose(fp);
}
