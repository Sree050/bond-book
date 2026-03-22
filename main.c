#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct DOB {
    int day, month, year;
};
struct Person {
    char name[100];
    char nick_name[50];
    char relationship[50];
    struct DOB dob;
    int phone_number[10];
    char address[200];
    char favourite[100];
    char likable_trait[100];
    char dislikable_trait[100];
    int place_met;
    char mutual_person[100];
    char favourite_thing[100];
    char socials[100];
    int likeliness;
    struct Person *next;
};
#define FILENAME "people.dat"
void ADD() {
    struct Person p;
    printf("\n--- Add New Person ---\n");
    printf("Enter name: ");
    fgets(p.name, sizeof(p.name), stdin);
    strtok(p.name, "\n");
    printf("Enter nick name: ");
    fgets(p.nick_name, sizeof(p.nick_name), stdin);
    strtok(p.nick_name, "\n");
    printf("Enter relationship: ");
    fgets(p.relationship, sizeof(p.relationship), stdin);
    strtok(p.relationship, "\n");
    printf("Enter date of birth (DD MM YYYY): ");
    scanf("%d %d %d", &p.dob.day, &p.dob.month, &p.dob.year);
    printf("Enter 10-digit phone number (digits separated by space): ");
    for (int i = 0; i < 10; i++) scanf("%d", &p.phone_number[i]);
    getchar();
    printf("Enter address: ");
    fgets(p.address, sizeof(p.address), stdin);
    strtok(p.address, "\n");
    printf("Enter favourite: ");
    fgets(p.favourite, sizeof(p.favourite), stdin);
    strtok(p.favourite, "\n");
    printf("Enter likable trait: ");
    fgets(p.likable_trait, sizeof(p.likable_trait), stdin);
    strtok(p.likable_trait, "\n");
    printf("Enter dislikable trait: ");
    fgets(p.dislikable_trait, sizeof(p.dislikable_trait), stdin);
    strtok(p.dislikable_trait, "\n");
    printf(
        "Enter place met (choose number from the options below):\n"
        "1. Home (family friends, neighbors, guests)\n"
        "2. School\n3. College / University\n4. Workplace / Office\n"
        "5. Through Friends or Family Introductions\n"
        "6. Public Places (parks, malls, cafes, libraries)\n"
        "7. Social Media Platforms (Instagram, Facebook, etc.)\n"
        "8. Events or Gatherings (parties, weddings, celebrations)\n"
        "9. Travel (tours, solo trips, hostels, airports)\n"
        "10. Clubs / Classes / Hobbies (gym, sports, music, etc.):\n"
        "Enter your choice: "
    );
    scanf("%d", &p.place_met);
    getchar();
    printf("Enter mutual person: ");
    fgets(p.mutual_person, sizeof(p.mutual_person), stdin);
    strtok(p.mutual_person, "\n");
    printf("Enter favourite thing: ");
    fgets(p.favourite_thing, sizeof(p.favourite_thing), stdin);
    strtok(p.favourite_thing, "\n");
    printf("Enter socials: ");
    fgets(p.socials, sizeof(p.socials), stdin);
    strtok(p.socials, "\n");
    printf("Enter likeliness (0 to 5): ");
    scanf("%d", &p.likeliness);
    getchar();
    FILE *txt = fopen("person.txt", "a");
    if (!txt) { printf("Error opening person.txt!\n"); return; }
    fprintf(txt, "%s|%s|%d|%d-%d-%d|", p.name, p.nick_name, p.relationship, p.dob.day, p.dob.month, p.dob.year);
    for (int i=0;i<10;i++) fprintf(txt, "%d", p.phone_number[i]);
    fprintf(txt, "|%s|%s|%s|%d|%s|%s|%s|%d\n", p.address, p.favourite, p.likable_trait, p.place_met, p.mutual_person, p.favourite_thing, p.socials, p.likeliness);
    fclose(txt);
    FILE *bin = fopen(FILENAME, "ab");
    if (!bin) { printf("Error opening %s!\n", FILENAME); return; }
    fwrite(&p, sizeof(struct Person), 1, bin);
    fclose(bin);
    printf("Person added successfully (to person.txt and people.dat)!\n");
}
void displayByName(const char *targetName) {
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp) { printf("Error opening file.\n"); return; }
    struct Person p;
    int found = 0;
    while (fread(&p, sizeof(struct Person), 1, fp)) {
        if (strcmp(p.name, targetName) == 0) {
            printf("\n--- Details of %s ---\n", p.name);
            printf("Nickname: %s\n", p.nick_name);
            printf("Relationship: %s\n", p.relationship);
            printf("Date of Birth: %02d-%02d-%04d\n", p.dob.day, p.dob.month, p.dob.year);
            printf("Phone Number: "); for (int i=0;i<10;i++) printf("%d", p.phone_number[i]); printf("\n");
            printf("Address: %s\n", p.address);
            printf("Favourite Memory: %s\n", p.favourite);
            printf("Likable Trait: %s\n", p.likable_trait);
            printf("Dislikable Trait: %s\n", p.dislikable_trait);
            printf("Place Met: ");
            switch(p.place_met)
            {
                case 1:printf(" Home (family friends, neighbors, guests)\n");break;
                case 2:printf(" School\n");break;
                case 3:printf("College / University\n");break;
                case 4: printf("Workplace / Office\n");break;
                case 5:printf(" Through Friends or Family Introductions\n");break;
                case 6:printf(" Public Places (parks, malls, cafes, libraries)\n");break;
                case 7:printf(" Social Media Platforms (Instagram, Facebook, etc.)\n");break;
                case 8:printf(" Events or Gatherings (parties, weddings, celebrations)\n");break;
                case 9:printf(" Travel (tours, solo trips, hostels, airports)\n");break;
                case 10:printf(" Clubs / Classes / Hobbies (gym, sports, music, etc.):\n");break;
            }
            printf("Mutual Person: %s\n", p.mutual_person);
            printf("Favourite Thing: %s\n", p.favourite_thing);
            printf("Socials: %s\n", p.socials);
            printf("Likeliness (0-5): %d\n", p.likeliness);
            found = 1; break;
        }
    }
    if (!found) printf("No record found for '%s'.\n", targetName);
    fclose(fp);
}
void deleteByName(const char *targetName) {
    FILE *fp = fopen(FILENAME, "rb"), *temp = fopen("temp.dat", "wb");
    if (!fp || !temp) { printf("Error opening files.\n"); if(fp) fclose(fp); if(temp) fclose(temp); return; }
    struct Person p; int found=0;
    while (fread(&p, sizeof(struct Person), 1, fp))
        if (strcmp(p.name, targetName) != 0) fwrite(&p, sizeof(struct Person), 1, temp);
        else found=1;
    fclose(fp); fclose(temp);
    remove(FILENAME); rename("temp.dat", FILENAME);
    printf(found ? "Record deleted successfully.\n" : "No record found for '%s'.\n", targetName);
}
void updateByName(const char *targetName) {
    FILE *fp = fopen(FILENAME, "rb+");
    if (!fp) { printf("Error opening file.\n"); return; }
    struct Person p; int found=0;
    while (fread(&p, sizeof(struct Person), 1, fp)) {
        if (strcmp(p.name, targetName)==0) {
            printf("Record found. Enter new details:\n");
            printf("Enter new nickname: "); fgets(p.nick_name, sizeof(p.nick_name), stdin); strtok(p.nick_name, "\n");
            printf("Enter new relationship: "); fgets(p.relationship, sizeof(p.relationship), stdin); strtok(p.relationship, "\n");
            printf("Enter new date of birth (DD MM YYYY): "); scanf("%d %d %d", &p.dob.day, &p.dob.month, &p.dob.year);
            printf("Enter new 10-digit phone number (digits separated by spaces): ");
            for(int i=0;i<10;i++) scanf("%d",&p.phone_number[i]); getchar();
            printf("Enter new address: "); fgets(p.address, sizeof(p.address), stdin); strtok(p.address, "\n");
            printf("Enter new favourite: "); fgets(p.favourite, sizeof(p.favourite), stdin); strtok(p.favourite, "\n");
            printf("Enter new likable trait: "); fgets(p.likable_trait, sizeof(p.likable_trait), stdin); strtok(p.likable_trait, "\n");
            printf("Enter new dislikable trait: "); fgets(p.dislikable_trait, sizeof(p.dislikable_trait), stdin); strtok(p.dislikable_trait, "\n");
            printf("Enter new place met: "); scanf("%d",&p.place_met); getchar();
            printf("Enter new mutual person: "); fgets(p.mutual_person, sizeof(p.mutual_person), stdin); strtok(p.mutual_person, "\n");
            printf("Enter new favourite thing: "); fgets(p.favourite_thing, sizeof(p.favourite_thing), stdin); strtok(p.favourite_thing, "\n");
            printf("Enter new socials: "); fgets(p.socials, sizeof(p.socials), stdin); strtok(p.socials, "\n");
            printf("Enter new likeliness (0 to 5): "); scanf("%d",&p.likeliness); getchar();
            fseek(fp, -sizeof(struct Person), SEEK_CUR); fwrite(&p, sizeof(struct Person), 1, fp);
            printf("Record updated successfully.\n");
            found=1; break;
        }
    }
    if (!found) printf("No record found for '%s'.\n", targetName);
    fclose(fp);
}
int main() {
    int option; char name[100];
    do {
        printf("\n--- Person Records Menu ---\n");
        printf("1. Add Person\n2. Display Person\n3. Delete Person\n4. Update Person\n0. Exit\nEnter choice: ");
        scanf("%d",&option); getchar();
        switch(option){
            case 1: ADD(); break;
            case 2: printf("Enter name to display: "); fgets(name, sizeof(name), stdin); strtok(name, "\n"); displayByName(name); break;
            case 3: printf("Enter name to delete: "); fgets(name, sizeof(name), stdin); strtok(name, "\n"); deleteByName(name); break;
            case 4: printf("Enter name to update: "); fgets(name, sizeof(name), stdin); strtok(name, "\n"); updateByName(name); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n"); break;
        }
    } while(option!=0);
    return 0;
}
