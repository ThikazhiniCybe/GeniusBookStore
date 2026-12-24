#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

struct Book {
	string id;
	string title;
	string author;
	double price;
	int stock;


};

const int MAX_BOOKS = 100;
Book books[MAX_BOOKS];
int bookcount = 0;

int totalBookSold = 0;
double totalRevenue = 0;
int outOfStock = 0;

static void AddBook() {

	int count;

	cout << "\n------------------------------------------";
	cout << "\nEnter data for below questions to add book";
	cout << "\n------------------------------------------\n";

	cout << "\nHow many books do you want to add: ";
	cin >> count;
	cin.ignore();

	if (bookcount + count > MAX_BOOKS) {

		cout << "\nBook Limit reached (" << MAX_BOOKS << "). Cannot add more!\n";
		return;
	}
	for (int i = 0; i < count; ++i) {
		Book addbook;

		cout << "\nEnter Details For Book NO:" << (i + 1) << "\n";

		bool unique = false;

		while (!unique) {

			cout << "\nEnter the ID of the book: ";
			getline(cin, addbook.id);
			unique = true;

			for (int j = 0; j < bookcount; ++j) {
				if (books[j].id == addbook.id) {
					cout << "\nBook ID already exist! please enter a unique ID.\n";
					unique = false;
					break;

				}
			}

		}
		cout << "Enter the Title of the Book: ";
		getline(cin, addbook.title);

		cout << "Enter the author of the Book: ";
		getline(cin, addbook.author);

		cout << "Enter the Price of the Book:";
		cin >> addbook.price;

		cout << "Enter the Stock quantity: ";
		cin >> addbook.stock;
		cin.ignore();

		books[bookcount++] = addbook;
	}
	cout << "\nBook(s) Added Successfully\n";
}
	
static void ViewBookDetails() {

	if (bookcount == 0) {
		cout << "\nNo Available Books!\n";
		return;
	}
	cout << "\n----------------------";
	cout << "\nBook Details\n";
	cout << "----------------------\n";

	for (int i = 0; i < bookcount; i++) {
		cout << "\nBook NO: " << (i + 1) <<"\n";
		cout << "ID     :" << books[i].id << "\n";
		cout << "Title  :" << books[i].title << "\n";
		cout << "Author :" << books[i].author << "\n";
		cout << "Price  :" << books[i].price << "\n";
		cout << "Stock  :" << books[i].stock << "\n";
	
	}
}

static void ManageSales() {
	cout << "\n--------------------------------------------------\n";
	cout << "|                 Sales Summary                    |";
	cout << "\n--------------------------------------------------\n";
	cout << "1. Total Books Sold  : " << totalBookSold << "Copies.\n";
	cout << "2. Total Revenue : Rs." << totalRevenue << "\n";
	cout << "3. Book Out of Stock Today : " << outOfStock << "\n";

	if (totalBookSold == 0) {
		cout << "\nNo Sales Have Been Made Yet\n";
	}
}

static void UpdateBook() {

	if (bookcount == 0) {
		cout << "\nNo Available Books to update!\n";
		return;
	}

	string id;
	cout << "\n----------------------------------------------------";
	cout << "\n          Enter the following data to update        ";
	cout << "\n----------------------------------------------------";
	cout << "\nEnter Book ID to Update: ";
	cin >> id;
	cin.ignore();

	for (int i = 0; i < bookcount; i++) {
		if (books[i].id == id) {
			cout << "Enter New Title: ";
			getline(cin, books[i].title);

			cout << "Enter New Author: ";
			getline(cin, books[i].author);

			cout << " Enter New Price:  ";
			cin >> books[i].price;

			cout << "Enter New Stock Quantity: ";
			cin >> books[i].stock;

			cout << "Book Updated Successfully!";
			return;
		}
	}
	cout << "Book with ID " << id << " not found!\n";
}

static void DeleteBook() {

	if (bookcount == 0) {
		cout << "\nNo Available Books to Delete!\n";
		return;
	}

	string id;
	cout << "\nEnter Book ID to Delete: ";
	cin >> id;

	for (int i = 0; i < bookcount; i++) {
		if (books[i].id == id) {
			for (int j = i; j < bookcount - 1; ++j) {
				books[j] = books[j + 1];
			}
			bookcount--;
			cout << "\nBook Deleted Successfully!\n";
			return;

		}
	}
	cout << "Book with Id " << id << "Not Found!\n";
}

static void SearchBook() {
	if (bookcount == 0) {
		cout << "\nNo Available Books to Search\n";
		return;

	}

	string title;
	cout << "\nEnter the Title to Search: ";
	cin.ignore();
	getline(cin, title);

	bool found = false;
	for (int i = 0; i < bookcount; i++) {
		if (books[i].title == title) {
			cout << "\nBook Found:\n";

			cout << "ID      :" << books[i].id << "\n";
			cout << "Title   :" << books[i].title << "\n";
			cout << "Author  :" << books[i].author << "\n";
			cout << "Price   :Rs." << books[i].price << "\n";
			cout << "Quantity: " << books[i].stock << "\n";

			found = true;
			break;
		}
	}
	if (!found) {
		cout << "Book Not Found!\n";
	}
	
}
static void PurchaseBook() {
	if (bookcount == 0) {
		cout << "\nNo Available Book to Purchase!\n";
		return;
	}

	string id;
	int quantity;
	double totalorder = 0;

	cout << "\nEnter Book ID to Purchase: ";
	cin >> id;

	for (int i = 0; i < bookcount; ++i) {
		if (books[i].id == id) {
			if (books[i].stock <= 0) {
				cout << "\nBook is out of Stock!.\n";
				
				return;
			}
			cout << "Enter Quantity: ";
			cin >> quantity;

			if (cin.fail() || quantity <= 0) {
				cin.clear();
				cin.ignore(100, '\n');
				cout << "Invalid Quantity! Must be greater than 0.\n";
				return;
			}
			if (quantity > books[i].stock) {
				cout << "Not enough stock!\n";
				return;

			}

			books[i].stock -= quantity;
			totalBookSold += quantity;

			double total = quantity * books[i].price;
			totalRevenue += total;
			totalorder += total;

			cout << "\nPurchase Successful!\n";
			cout << "Total: Rs." << total << "\n";

			if (books[i].stock == 0) {
				for (int j = i; j < bookcount - 1; ++j) {
					books[j] = books[j + 1];
				}
				bookcount--;
				outOfStock++;
				cout << "That was the last one! Book Removed from system.\n";
			}
			return;
		}
	}
	cout << "Book Not Found!\n";
}

static void ViewCompanyDetails() {
	cout << "\n````````````````````````````````````````````````````````````\n";
	cout << "             GENIUS BOOK COMPANY INFO MENU                    \n";
	cout << "``````````````````````````````````````````````````````````````\n";
	cout << "|Name          :Genius Book Pvt.Ltd                          |\n";
	cout << "|Address       :No.09, Main Road, Hamptonlane.               |\n";
	cout << "|Phone         :+96 111333747                                |\n";
	cout << "|Email         :geniusbook@gmail.com                         |\n";
	cout << "|Website       :WWW.geniusbook.lk                            |\n";
	cout << "|Description   :Your Trusted Partner in Knowladge and Reading|\n";
	cout << "------------------------Service------------------------------\n";
	cout << "|                -Online Book Ordering                       |\n";
	cout << "|                - Membership Discount                       |\n";
	cout << "|                -Reading Events and Book Clubs              |\n";
	cout << "----------------------Open Hours-----------------------------\n";
	cout << "|          -Monday to friday :9 Am- 6 PM                     |\n";
	cout << "|          -Satueday        :10 Am- 4 PM                     |\n";
	cout << "|          -Sunday           :Closed                         |\n";
	cout << "//     --Where Every Page Begins Your Next Journey--        //\n";
}

static void Logout() {
	cout << "Logging Out";
	for (int i = 0; i < 3; i++) {
		cout << ".";
		Sleep(600);
	}
	cout << "\n";
	int main();
}

static string Checklogin() {
	string username, password;
	for (int attempts = 1; attempts <= 3; ++attempts) {
		cout << "\n----------------------------------------------";
		cout << "\n              Genius Book Login                ";
		cout << "\n----------------------------------------------\n";

		cout << "Enter Username (admin/user): ";
		cin >> username;

		cout << "\nEnter Password (189/153): ";
		cin >> password;

		if (username == "admin" && password == "189") {
			cout << "\nLoading";

			for (int i = 0; i < 3; ++i) {
				cout << ".";
				Sleep(600);
			}
			cout << "\nAdmin, Login Successfully\n";
			return "admin";
		}
		else if (username == "user" && password == "153") {

			cout << "Loading";
			for (int i = 0; i < 3; ++i) {
				cout << ".";
				Sleep(600);
			}
			cout << "\nUser, Login Successfully\n";
			return "user";
		}
		else {
			cout << "Invalid Credential, Try Again.\n";
		}
	}
	cout << "Too Many Failed Attempts. \n";
	return " Denied";
}

static void UserMenu() {
	int choice;
	do {

		cout << "\n`````````````````````````````";
		cout << "\n            User Menu        ";
		cout << "\n`````````````````````````````\n";
		cout << "1. View Book Details\n";
		cout << "2. Search Books\n";
		cout << "3. Purchase Book\n";
		cout << "4. View Company Details\n";
		cout << "5. Logout\n";

		cout << "\nEnter Your Choice: ";
		cin >> choice;

		switch (choice) {
		case 1: ViewBookDetails(); break;
		case 2: SearchBook(); break;
		case 3: PurchaseBook(); break;
		case 4: ViewCompanyDetails(); break;
		case 5: Logout(); break;
		default: cout << "Invalid Choice. Try Again.\n";

		}

	} while (choice != 5);
}
static void AdminMenu() {
	int choice;
	do {
		cout << "\n````````````````````````````````";
		cout << "\n           Admin Menu           \n";
		cout << "``````````````````````````````````\n";
		cout << "1. Add Book \n";
		cout << "2. View Book Details\n"; 
		cout << "3. Update Book\n";
		cout << "4. Delete Book\n";
		cout << "5. Manage Sales\n";
		cout << "6. View Company Details\n";
		cout << "7. Search Book\n";
		cout << "8. Logout\n";

		cout << "Enter Your Choice: ";
	    cin >> choice; 

		switch (choice) {
		case 1: AddBook(); break;
		case 2: ViewBookDetails(); break;
		case 3: UpdateBook(); break;
		case 4: DeleteBook(); break;
		case 5: ManageSales(); break;
		case 6: ViewCompanyDetails(); break;
		case 7: SearchBook(); break;
		case 8: Logout(); break;
		default: cout << "Invalid Choice. Try Again.\n";

		}
	} while (choice != 8);

}

int main() {
	int choice;
	while (true) {
		cout << "|------------------------|\n";
		cout << "|  Genius Book Store     |\n";
		cout << "|------------------------|\n";
		cout << "|1. Login                |\n";
		cout << "|2. Exit                 |\n";
		cout << "|------------------------|\n";

		cout << "Enter Your Choice: ";
		cin >> choice;

		if(choice == 1) {
			string role = Checklogin();
			if (role == "admin") AdminMenu();
			else if (role == "user") UserMenu();
			else cout << "Returning to MainMenu.....\n";

		}
		else if (choice == 2) {
			cout << "\nThankyou for using Genius Book. Bye for now ^-^\n";
			break;
		}
		else {
			cout << "Ivalid choice. Please try Again.\n";
		}
	}
}