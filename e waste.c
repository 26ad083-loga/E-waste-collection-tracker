#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#define DATA_FILE "ewaste_records.dat"
#define TEMP_FILE "ewaste_temp.dat"
#define NAME_LEN 50
#define CAT_LEN 30
#define DATE_LEN 11
#define ADDR_LEN 80
#define BUF_LEN 200
union Location {
 int pointCode;
 char address[ADDR_LEN];
};
struct Record {
 int id;
 char donor[NAME_LEN];
 char category[CAT_LEN];
 float weight;
 char date[DATE_LEN];
 int mode; /* 1 = drop-off, 2 = pickup */
 union Location place;
};
/* Function prototypes */
void menu(void);
void addRecord(void);
void displayRecords(void);
void searchRecord(void);
void updateRecord(void);
void deleteRecord(void);
void summary(void);
int loadRecords(struct Record **list);
int saveRecords(const struct Record *list, int count);
int findIndex(const struct Record *list, int count, int id);
int nextId(const struct Record *list, int count);
int getInt(const char *prompt, int min, int max);
float getFloat(const char *prompt, float min, float max);
void getText(const char *prompt, char *out, int size);
void getDate(char date[]);
int validDate(const char date[]);
int selectCategory(char category[]);
int selectMode(void);
void clearLine(void);
void showRecord(const struct Record *r);
float totalWeightRecursive(const struct Record *list, int count);
int main(void) {
 int choice;
 static int menuCount = 0; /* static storage class */
 do {
 menuCount++;
Page 12 E-WASTE COLLECTION TRACKER — C MINI PROJECT
Complete C source code (continued)
 menu();
 choice = getInt("Enter choice: ", 1, 8);
 switch (choice) {
 case 1: addRecord(); break;
 case 2: displayRecords(); break;
 case 3: searchRecord(); break;
 case 4: updateRecord(); break;
 case 5: deleteRecord(); break;
 case 6: summary(); break;
 case 7:
 printf("\nMenu displayed %d times this session.\n", menuCount);
 printf("Data file: %s\n", DATA_FILE);
 break;
 case 8:
 printf("\nThank you for using E-Waste Collection Tracker!\n");
 break;
 }
 } while (choice != 8);
 return 0;
}
void menu(void) {
 printf("\n==========================================\n");
 printf(" E-WASTE COLLECTION TRACKER\n");
 printf("==========================================\n");
 printf("1. Add Collection Record\n");
 printf("2. Display All Records\n");
 printf("3. Search Record by ID\n");
 printf("4. Update Record\n");
 printf("5. Delete Record\n");
 printf("6. Collection Summary\n");
 printf("7. About / File Information\n");
 printf("8. Exit\n");
 printf("==========================================\n");
}
void clearLine(void) {
 int ch;
 while ((ch = getchar()) != '\n' && ch != EOF) { }
}
void getText(const char *prompt, char *out, int size) {
 char buf[BUF_LEN], *start, *end;
 size_t len;
 while (1) {
 printf("%s", prompt);
 if (fgets(buf, sizeof(buf), stdin) == NULL) exit(1);
 len = strlen(buf);
 if (len > 0 && buf[len - 1] == '\n') {
 buf[len - 1] = '\0';
 } else {
 clearLine();
 printf("Input is too long. Try again.\n");
 continue;
 }
Page 13 E-WASTE COLLECTION TRACKER — C MINI PROJECT
Complete C source code (continued)
 start = buf;
 while (isspace((unsigned char)*start)) start++;
 end = start + strlen(start);
 while (end > start && isspace((unsigned char)end[-1])) end--;
 *end = '\0';
 if (*start == '\0') {
 printf("Input cannot be empty.\n");
 continue;
 }
 if ((int)strlen(start) >= size) {
 printf("Maximum length is %d characters.\n", size - 1);
 continue;
 }
 strcpy(out, start);
 return;
 }
}
int getInt(const char *prompt, int min, int max) {
 char buf[BUF_LEN], *end;
 long value;
 while (1) {
 printf("%s", prompt);
 if (fgets(buf, sizeof(buf), stdin) == NULL) exit(1);
 if (strchr(buf, '\n') == NULL) clearLine();
 errno = 0;
 value = strtol(buf, &end, 10);
 while (isspace((unsigned char)*end)) end++;
 if (errno == 0 && end != buf && *end == '\0' &&
 value >= min && value <= max)
 return (int)value;
 printf("Invalid input. Enter a value from %d to %d.\n", min, max);
 }
}
float getFloat(const char *prompt, float min, float max) {
 char buf[BUF_LEN], *end;
 float value;
 while (1) {
 printf("%s", prompt);
 if (fgets(buf, sizeof(buf), stdin) == NULL) exit(1);
 if (strchr(buf, '\n') == NULL) clearLine();
 errno = 0;
 value = strtof(buf, &end);
 while (isspace((unsigned char)*end)) end++;
 if (errno == 0 && end != buf && *end == '\0' &&
 value >= min && value <= max)
 return value;
 printf("Enter a valid value from %.2f to %.2f.\n", min, max);
 }
}
int validDate(const char date[]) {
 int d, m, y, days[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
 int i;
Page 14 E-WASTE COLLECTION TRACKER — C MINI PROJECT
Complete C source code (continued)
 if (strlen(date) != 10 || date[2] != '-' || date[5] != '-') return 0;
 for (i = 0; i < 10; i++)
 if (i != 2 && i != 5 && !isdigit((unsigned char)date[i])) return 0;
 d = (date[0]-'0')*10 + date[1]-'0';
 m = (date[3]-'0')*10 + date[4]-'0';
 y = (date[6]-'0')*1000 + (date[7]-'0')*100 +
 (date[8]-'0')*10 + date[9]-'0';
 if (y < 2000 || m < 1 || m > 12) return 0;
 if (y % 400 == 0 || (y % 4 == 0 && y % 100 != 0)) days[2] = 29;
 return d >= 1 && d <= days[m];
}
void getDate(char date[]) {
 while (1) {
 getText("Collection date (DD-MM-YYYY): ", date, DATE_LEN);
 if (validDate(date)) return;
 printf("Invalid date. Enter a real date as DD-MM-YYYY.\n");
 }
}
int selectCategory(char category[]) {
 int choice;
 printf("\nE-Waste Category\n");
 printf("1. Computers / Laptops\n2. Mobiles / Tablets\n");
 printf("3. Batteries\n4. Cables / Chargers\n5. Other Electronics\n");
 choice = getInt("Select category (1-5): ", 1, 5);
 switch (choice) {
 case 1: strcpy(category, "Computers/Laptops"); break;
 case 2: strcpy(category, "Mobiles/Tablets"); break;
 case 3: strcpy(category, "Batteries"); break;
 case 4: strcpy(category, "Cables/Chargers"); break;
 case 5: strcpy(category, "Other Electronics"); break;
 }
 return choice;
}
int selectMode(void) {
 printf("\nCollection method\n1. Drop-off\n2. Doorstep pickup\n");
 return getInt("Select method (1-2): ", 1, 2);
}
int loadRecords(struct Record **list) {
 FILE *fp;
 struct Record item, *temp;
 int count = 0;
 *list = NULL;
 fp = fopen(DATA_FILE, "rb");
 if (fp == NULL) return 0; /* no file on first run */
 while (fread(&item, sizeof(item), 1, fp) == 1) {
 temp = (struct Record *)realloc(*list, (count + 1) * sizeof(item));
 if (temp == NULL) {
 printf("Memory allocation failed.\n");
 free(*list);
 *list = NULL;
 fclose(fp);
 return -1;
Page 15 E-WASTE COLLECTION TRACKER — C MINI PROJECT
Complete C source code (continued)
 }
 *list = temp;
 (*list)[count++] = item;
 }
 if (ferror(fp)) printf("File read error.\n");
 fclose(fp);
 return count;
}
int saveRecords(const struct Record *list, int count) {
 FILE *fp = fopen(DATA_FILE, "wb");
 if (fp == NULL) {
 printf("Cannot open data file for writing.\n");
 return 0;
 }
 if (count > 0 &&
 fwrite(list, sizeof(struct Record), count, fp) != (size_t)count) {
 printf("File write error.\n");
 fclose(fp);
 return 0;
 }
 fclose(fp);
 return 1;
}
int findIndex(const struct Record *list, int count, int id) {
 int i;
 for (i = 0; i < count; i++)
 if ((list + i)->id == id) return i; /* pointer arithmetic */
 return -1;
}
int nextId(const struct Record *list, int count) {
 int i, max = 1000;
 for (i = 0; i < count; i++)
 if (list[i].id > max) max = list[i].id;
 return max + 1;
}
void addRecord(void) {
 struct Record *list = NULL, *temp, item;
 int count, mode;
 count = loadRecords(&list);
 if (count < 0) return;
 item.id = nextId(list, count);
 printf("\n--- ADD COLLECTION RECORD ---\n");
 getText("Donor name: ", item.donor, NAME_LEN);
 selectCategory(item.category);
 item.weight = getFloat("E-waste weight in kg (0.01-10000): ", 0.01f, 10000.0f);
 getDate(item.date);
 mode = selectMode();
 item.mode = mode;
 if (mode == 1)
 item.place.pointCode = getInt("Drop-off point code (1-999): ", 1, 999);
 else
 getText("Pickup address: ", item.place.address, ADDR_LEN);
Page 16 E-WASTE COLLECTION TRACKER — C MINI PROJECT
Complete C source code (continued)
 temp = (struct Record *)realloc(list, (count + 1) * sizeof(item));
 if (temp == NULL) {
 printf("Memory allocation failed. Record not added.\n");
 free(list);
 return;
 }
 list = temp;
 list[count] = item;
 if (saveRecords(list, count + 1)) {
 printf("\nRecord added successfully! Collection ID: %d\n", item.id);
 }
 free(list);
}
void showRecord(const struct Record *r) {
 printf("\n--------------------------------------\n");
 printf("Collection ID : %d\n", r->id);
 printf("Donor name : %s\n", r->donor);
 printf("Category : %s\n", r->category);
 printf("Weight : %.2f kg\n", r->weight);
 printf("Date : %s\n", r->date);
 if (r->mode == 1) {
 printf("Method : Drop-off\n");
 printf("Point code : %d\n", r->place.pointCode);
 } else {
 printf("Method : Doorstep pickup\n");
 printf("Address : %s\n", r->place.address);
 }
 printf("--------------------------------------\n");
}
void displayRecords(void) {
 struct Record *list = NULL;
 int count, i;
 count = loadRecords(&list);
 if (count < 0) return;
 printf("\n--- ALL COLLECTION RECORDS ---\n");
 if (count == 0) printf("No records found.\n");
 for (i = 0; i < count; i++) showRecord(&list[i]);
 if (count > 0) printf("Total records: %d\n", count);
 free(list);
}
void searchRecord(void) {
 struct Record *list = NULL;
 int count, id, index;
 count = loadRecords(&list);
 if (count < 0) return;
 id = getInt("Enter collection ID: ", 1001, 2147483647);
 index = findIndex(list, count, id);
 if (index == -1) printf("Record not found.\n");
 else showRecord(&list[index]);
 free(list);
}
void updateRecord(void) {
Page 17 E-WASTE COLLECTION TRACKER — C MINI PROJECT
Complete C source code (continued)
 struct Record *list = NULL;
 int count, id, index, mode;
 count = loadRecords(&list);
 if (count < 0) return;
 id = getInt("Enter ID to update: ", 1001, 2147483647);
 index = findIndex(list, count, id);
 if (index == -1) {
 printf("Record not found.\n");
 free(list);
 return;
 }
 printf("Enter updated details:\n");
 getText("Donor name: ", list[index].donor, NAME_LEN);
 selectCategory(list[index].category);
 list[index].weight = getFloat("Weight in kg: ", 0.01f, 10000.0f);
 getDate(list[index].date);
 mode = selectMode();
 list[index].mode = mode;
 if (mode == 1)
 list[index].place.pointCode = getInt("Drop-off point code: ", 1, 999);
 else
 getText("Pickup address: ", list[index].place.address, ADDR_LEN);
 if (saveRecords(list, count)) printf("Record updated successfully.\n");
 free(list);
}
void deleteRecord(void) {
 struct Record *list = NULL;
 FILE *fp;
 int count, id, index, i, newCount;
 count = loadRecords(&list);
 if (count < 0) return;
 if (count == 0) {
 printf("No records to delete.\n");
 free(list);
 return;
 }
 id = getInt("Enter ID to delete: ", 1001, 2147483647);
 index = findIndex(list, count, id);
 if (index == -1) {
 printf("Record not found.\n");
 free(list);
 return;
 }
 fp = fopen(TEMP_FILE, "wb");
 if (fp == NULL) {
 printf("Cannot create temporary file.\n");
 free(list);
 return;
 }
 for (i = 0; i < count; i++) {
 if (i != index)
 fwrite(&list[i], sizeof(struct Record), 1, fp);
Page 18 E-WASTE COLLECTION TRACKER — C MINI PROJECT
Complete C source code (continued)
 }
 fclose(fp);
 remove(DATA_FILE);
 if (rename(TEMP_FILE, DATA_FILE) == 0)
 printf("Record deleted successfully.\n");
 else
 printf("Could not replace the data file.\n");
 newCount = count - 1;
 (void)newCount;
 free(list);
}
/* Recursive function demonstrates recursion and calculates total weight. */
float totalWeightRecursive(const struct Record *list, int count) {
 if (count <= 0) return 0.0f;
 return list[count - 1].weight + totalWeightRecursive(list, count - 1);
}
void summary(void) {
 struct Record *list = NULL;
 const char *cats[5] = {"Computers/Laptops", "Mobiles/Tablets",
 "Batteries", "Cables/Chargers", "Other Electronics"};
 float weights[5] = {0, 0, 0, 0, 0};
 int counts[5] = {0, 0, 0, 0, 0};
 int count, i, j;
 count = loadRecords(&list);
 if (count < 0) return;
 if (count == 0) {
 printf("No collection data available.\n");
 free(list);
 return;
 }
 for (i = 0; i < count; i++) {
 for (j = 0; j < 5; j++) {
 if (strcmp(list[i].category, cats[j]) == 0) {
 weights[j] += list[i].weight;
 counts[j]++;
 break;
 }
 }
 }
 printf("\n--- COLLECTION SUMMARY ---\n");
 printf("Total records : %d\n", count);
 printf("Total weight : %.2f kg\n",
 totalWeightRecursive(list, count));
 printf("\nCategory-wise collection:\n");
 for (j = 0; j < 5; j++)
 printf("%-22s : %d record(s), %.2f kg\n",
 cats[j], counts[j], weights[j]);
 free(list);
}
