#include<stdio.h>
#include<string.h>
struct packages{
	char destination[30];
	char hotel_type[15];
	char vehicle_type[15];
	int days;
	float price;
};
struct customer{
	char name[20];
	char cnic[20];
	char date[30];
	int persons;
};
void savePackage(char destination[30], char hotel_type[15], char vehicle_type[15], int days, float price){
	FILE *fp;
	fp=fopen("packages.txt", "a");
	if(fp==NULL){
		printf("Error\n");
	}
	else{
		fprintf(fp, "%s|%s|%s|%d|%f\n", destination, hotel_type, vehicle_type, days, price);
	}
	fclose(fp);
}
void viewPackage(){
	FILE *fp = fopen("packages.txt", "r");

    if(fp == NULL){
        printf("File not found!");
        return;
    }

    struct packages p;
    char line[200];
	while(fgets(line, sizeof(line), fp) != NULL){
    	sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%f", p.destination, p.hotel_type, p.vehicle_type, &p.days, &p.price);
    	printf("Destination: %s\tHotel Type: %s\tVehicle Type: %s\tDays: %d\tPrice: %.2f\n", p.destination, p.hotel_type, p.vehicle_type, p.days, p.price);
	}
    fclose(fp);
}
void customizePackage(){
	struct packages p;
	float distance;
	int packageType;
	printf("Enter Destination\n");
	scanf(" %[^\n]", p.destination);
	printf("Enter Package Type (Hotel And Vehicle)\n1. First Class\n2. Business Class\n3. Economy\n");
	scanf(" %d", &packageType);
	printf("Enter Days\n");
	scanf("%d", &p.days);
	printf("Enter Distance in Km\n");
	scanf("%f", &distance);
	switch(packageType){
		case 1:
			p.price=2500*distance+(p.days*1000);
			strcpy(p.hotel_type, "First Class");
			strcpy(p.vehicle_type, "First Class");
			break;
		case 2:
			p.price=2000*distance+(p.days*800);
			strcpy(p.hotel_type, "Business Class");
			strcpy(p.vehicle_type, "Business Class");
			break;
		case 3:
			p.price=1500*distance+(p.days*600);
			strcpy(p.hotel_type, "Economy");
			strcpy(p.vehicle_type, "Economy");
			break;
		default: 
		printf("Invalid Package Type\n");
		return;
	}
	
	savePackage(p.destination, p.hotel_type, p.vehicle_type, p.days, p.price);
}
void saveBooking(char name[20], char cnic[20], int persons, char date[30], int package_number, float bill){
	FILE *fp;
	fp=fopen("booking.txt", "a");
	if(fp==NULL){
		printf("Error\n");
		return;
	}
	
	fprintf(fp, "%s|%s|%d|%s|%d|%f\n", name, cnic, persons, date, package_number, bill);
	fclose(fp);
}
void displayReceipt(struct customer c, struct packages p, float total){
	printf("\n--- Booking Receipt ---\n");
    printf("Name: %s\nCNIC: %s\n", c.name, c.cnic);
    printf("Destination: %s\nHotel: %s\nVehicle: %s\nDays: %d\n", 
           p.destination, p.hotel_type, p.vehicle_type, p.days);
    printf("Price per person: %.2f\nNumber of persons: %d\nTotal Price: %.2f\n", 
           p.price, c.persons, total);
    printf("----------------------\n");

}
void book(){
	struct packages p[100];
	struct customer c;
	int package_number;
	float bill;
	FILE *fp;
	fp=fopen("packages.txt", "r");
	if(!fp){
		printf("Packages Not Found!\n");
		return;
	}
	int count=0;
	char line[200];
	while(fgets(line, sizeof(line), fp) != NULL){
    	sscanf(line, "%[^|]|%[^|]|%[^|]|%d|%f", p[count].destination, p[count].hotel_type, p[count].vehicle_type, &p[count].days, &p[count].price);
    	count++;
	}
	fclose(fp);
	if(count==0){
		printf("Packages Not Available\n");
		return;
	}
	do{
		printf("Enter Package Number to Book\n");
		scanf("%d", &package_number);
		if(package_number<1 || package_number>count){
			printf("Invalid Package Number\n");
		}
	}while(package_number<1 || package_number>count);
	
	printf("Enter Your Name\n");
	scanf(" %[^\n]", c.name);
	printf("Enter CNIC Number\n");
	scanf(" %[^\n]", c.cnic);
	printf("Enter No of Persons\n");
	scanf("%d", &c.persons);
	printf("Enter Traveling Date (DD--MM--YY)\n");
	scanf(" %[^\n]", c.date);
	bill=p[package_number-1].price*c.persons;
	saveBooking(c.name, c.cnic, c.persons, c.date, package_number, bill);
	displayReceipt(c, p[package_number-1], bill);
}
void addPackage(){
	struct packages p;
	printf("Enter Destination\n");
	scanf(" %[^\n]", p.destination);
	printf("Enter Hotel Type\n");
	scanf(" %[^\n]", p.hotel_type);
	printf("Enter Vehicle Type\n");
	scanf(" %[^\n]", p.vehicle_type);
	printf("Enter Days\n");
	scanf("%d", &p.days);
	printf("Enter Price\n");
	scanf("%f", &p.price);
	savePackage(p.destination, p.hotel_type, p.vehicle_type, p.days, p.price);
}
void viewBookings(){
	char name[20];
	char cnic[20];
	int persons; 
	char date[30]; 
	int package_number;
	float bill;
	FILE *fp = fopen("booking.txt", "r");
	
    if(fp == NULL){
        printf("File not found!");
        return;
    }

    char line[200];
	while(fgets(line, sizeof(line), fp) != NULL){
    	sscanf(line, "%[^|]|%[^|]|%d|%[^|]|%d|%f", name, cnic, &persons, date, &package_number, &bill);
    	printf("Name: %s\tCNIC: %s\tPersons: %d\tDate: %s\tPackage Number: %d\tBill: %.2f\n", name, cnic, persons, date, package_number, bill);
	}
    fclose(fp);
}
void deletePackage() {
    FILE *fp, *temp;
    char line[200];
    int count = 1;
	int package_number;

    printf("Enter package number to delete: ");
    scanf("%d", &package_number);
    fp = fopen("packages.txt", "r");
    temp = fopen("temp.txt", "w");

    if (!fp || !temp) {
        printf("Error opening file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)) {
        if (count != package_number) {
            fputs(line, temp);
        }
        count++;
    }

    fclose(fp);
    fclose(temp);
    remove("packages.txt");
    rename("temp.txt", "packages.txt");
	printf("Package %d deleted successfully.\n", package_number);
}

void user(){
	int select;
		while(1){
			printf("Select\n1. View Packages\n2. Customize Package\n3. Book\n4. Main Menu\n");
			scanf("%d", &select);
		switch(select){
		case 1: 
			viewPackage();
			break;
		case 2:
			customizePackage();
			break;
		case 3:
			book();
			break;
		case 4: return;
		default:
			printf("Invalid\n");	
	}
	}
}
void admin(){
	int pin= 123456;
	int in_pin, attemp=0;
	do{
		printf("Enter PIN\n");
		scanf("%d", &in_pin);
		attemp++;
		if(in_pin!=pin){
			printf("Incorrect!\n");
			if(attemp==3) return;
		}
	}while(in_pin!=pin);
	int select;
		while(1){
			printf("Select\n1. View Packages\n2. Add Package\n3. View Bookings\n4. Delete Package\n5. Main Menu\n");
			scanf("%d", &select);
		switch(select){
		case 1: 
			viewPackage();
			break;
		case 2:
			addPackage();
			break;
		case 3:
			viewBookings();
			break;
		case 4:
			deletePackage();
			break;
		case 5: return;
		default:
			printf("Invalid\n");	
	}
	}
}
int main(){
	printf("Welcome to Tourist Management System\n");
	int select;
	while(1){
		printf("Select\n1. User\n2. Admin\n3. Exit\n");
		scanf("%d", &select);
		switch(select){
		case 1: 
			user();
			break;
		case 2:
			admin();
			break;
		case 3:
			printf("Exiting..");
			return 0;
		default:
			printf("Invalid\n");	
	}
	}
	return 0;
}