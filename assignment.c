
#include <stdio.h>
#include <string.h>

int emergencyMode = 0;

struct Donor
{
    int id;
    char name[50];
    int age;
    char bloodGroup[5];
    char phone[15];

    union
    {
        int cardNumber;
        char otherID[20];
    } identification;

    int idType;
};

struct BloodUnit
{
    char bloodGroup[5];
    int units;
};

struct BloodRequest
{
    char patientName[50];
    char bloodGroup[5];
    int units;
};

static int donorCount = 0;

void registerDonor(struct Donor *d);
void searchDonor(struct Donor *d);
void displayDonors(struct Donor *d);
void updateBloodStock(struct BloodUnit *b, int index, int units);
void checkAvailability(struct BloodUnit *b);
void recordDonation(struct Donor *d, struct BloodUnit *b);
void emergencyRequest(struct BloodUnit *b);
int findGroup(struct BloodUnit *b, char group[]);

int findGroup(struct BloodUnit *b, char group[])
{
    int i;

    for(i = 0; i < 8; i++)
    {
        if(strcmp(b[i].bloodGroup, group) == 0)
            return i;
    }

    return -1;
}

int main()
{
    struct Donor donors[100];

    struct BloodUnit stock[8] =
    {
        {"A+", 5},
        {"A-", 3},
        {"B+", 5},
        {"B-", 2},
        {"AB+", 3},
        {"AB-", 2},
        {"O+", 6},
        {"O-", 4}
    };

    int choice;

    do
    {
        printf("\n===== BLOOD BANK MANAGEMENT SYSTEM =====\n");
        printf("1. Register Donor\n");
        printf("2. Display Donors\n");
        printf("3. Search Donor\n");
        printf("4. Record Blood Donation\n");
        printf("5. Check Blood Availability\n");
        printf("6. Emergency Blood Request\n");
        printf("7. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                registerDonor(donors);
                break;

            case 2:
                displayDonors(donors);
                break;

            case 3:
                searchDonor(donors);
                break;

            case 4:
                recordDonation(donors, stock);
                break;

            case 5:
                checkAvailability(stock);
                break;

            case 6:
                emergencyRequest(stock);
                break;

            case 7:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while(choice != 7);

    return 0;
}

void registerDonor(struct Donor *d)
{
    FILE *fp;
    int index;

    if(donorCount >= 100)
    {
        printf("\nDonor limit reached!\n");
        return;
    }

    printf("\nEnter donor ID: ");
    scanf("%d", &d[donorCount].id);

    printf("Enter donor name: ");
    scanf(" %49[^\n]", d[donorCount].name);

    printf("Enter age: ");
    scanf("%d", &d[donorCount].age);

    printf("Enter blood group (A+, A-, B+, B-, AB+, AB-, O+, O-): ");
    scanf("%4s", d[donorCount].bloodGroup);

    index = findGroup(
        (struct BloodUnit[]) {
            {"A+", 0}, {"A-", 0}, {"B+", 0}, {"B-", 0},
            {"AB+", 0}, {"AB-", 0}, {"O+", 0}, {"O-", 0}
        },
        d[donorCount].bloodGroup
    );

    if(index == -1)
    {
        printf("\nInvalid blood group!\n");
        return;
    }

    printf("Enter phone number: ");
    scanf("%14s", d[donorCount].phone);

    printf("Identification type (1.Card Number 2.Other ID): ");
    scanf("%d", &d[donorCount].idType);

    if(d[donorCount].idType == 1)
    {
        printf("Enter card number: ");
        scanf("%d", &d[donorCount].identification.cardNumber);
    }
    else if(d[donorCount].idType == 2)
    {
        printf("Enter other ID: ");
        scanf("%19s", d[donorCount].identification.otherID);
    }
    else
    {
        printf("\nInvalid identification type!\n");
        return;
    }

    fp = fopen("donors.txt", "a");

    if(fp != NULL)
    {
        fprintf(fp, "%d %s %d %s %s ",
                d[donorCount].id,
                d[donorCount].name,
                d[donorCount].age,
                d[donorCount].bloodGroup,
                d[donorCount].phone);

        if(d[donorCount].idType == 1)
            fprintf(fp, "%d\n", d[donorCount].identification.cardNumber);
        else
            fprintf(fp, "%s\n", d[donorCount].identification.otherID);

        fclose(fp);
    }

    donorCount++;

    printf("\nDonor registered successfully!\n");
}

void displayDonors(struct Donor *d)
{
    int i;

    if(donorCount == 0)
    {
        printf("\nNo donors registered.\n");
        return;
    }

    printf("\n----- REGISTERED DONORS -----\n");

    for(i = 0; i < donorCount; i++)
    {
        printf("\nID: %d", d[i].id);
        printf("\nName: %s", d[i].name);
        printf("\nAge: %d", d[i].age);
        printf("\nBlood Group: %s", d[i].bloodGroup);
        printf("\nPhone: %s\n", d[i].phone);
    }
}

void searchDonor(struct Donor *d)
{
    char group[5];
    int i, found = 0;

    register int j;

    printf("\nEnter blood group to search: ");
    scanf("%4s", group);

    for(i = 0; i < donorCount; i++)
    {
        if(strcmp(d[i].bloodGroup, group) == 0)
        {
            printf("\nDonor ID: %d", d[i].id);
            printf("\nName: %s", d[i].name);
            printf("\nPhone: %s\n", d[i].phone);
            found = 1;
        }
    }

    if(found == 0)
        printf("\nNo matching donors found.\n");
}

void updateBloodStock(struct BloodUnit *b, int index, int units)
{
    b[index].units = b[index].units + units;
}

void checkAvailability(struct BloodUnit *b)
{
    int i;
    auto int total = 0;

    printf("\n----- BLOOD STOCK -----\n");

    for(i = 0; i < 8; i++)
    {
        printf("%s : %d units\n", b[i].bloodGroup, b[i].units);
        total = total + b[i].units;
    }

    printf("\nTotal blood units: %d\n", total);
}

void recordDonation(struct Donor *d, struct BloodUnit *b)
{
    FILE *fp;
    int id, i, index;

    printf("\nEnter donor ID: ");
    scanf("%d", &id);

    for(i = 0; i < donorCount; i++)
    {
        if(d[i].id == id)
            break;
    }

    if(i == donorCount)
    {
        printf("\nDonor not found!\n");
        return;
    }

    index = findGroup(b, d[i].bloodGroup);

    if(index == -1)
    {
        printf("\nInvalid blood group!\n");
        return;
    }

    updateBloodStock(b, index, 1);

    fp = fopen("donations.txt", "a");

    if(fp != NULL)
    {
        fprintf(fp, "Donor ID: %d Name: %s Blood Group: %s\n",
                d[i].id, d[i].name, d[i].bloodGroup);

        fclose(fp);
    }

    printf("\nDonation recorded successfully!\n");
    printf("Blood stock updated.\n");
}

void emergencyRequest(struct BloodUnit *b)
{
    struct BloodRequest r;
    FILE *fp;
    int index;

    emergencyMode = 1;

    printf("\nEnter patient name: ");
    scanf(" %49[^\n]", r.patientName);

    printf("Enter required blood group: ");
    scanf("%4s", r.bloodGroup);

    printf("Enter required units: ");
    scanf("%d", &r.units);

    if(r.units <= 0)
    {
        printf("\nInvalid number of units!\n");
        emergencyMode = 0;
        return;
    }

    index = findGroup(b, r.bloodGroup);

    if(index == -1)
    {
        printf("\nInvalid blood group!\n");
        emergencyMode = 0;
        return;
    }

    fp = fopen("requests.txt", "a");

    if(fp != NULL)
    {
        fprintf(fp, "%s %s %d\n",
                r.patientName, r.bloodGroup, r.units);

        fclose(fp);
    }

    if(b[index].units >= r.units)
    {
        updateBloodStock(b, index, -r.units);

        printf("\nBlood available!\n");
        printf("Emergency request completed.\n");
    }
    else
    {
        printf("\nNot enough blood stock available!\n");
        printf("Available units: %d\n", b[index].units);
    }

    emergencyMode = 0;
}

