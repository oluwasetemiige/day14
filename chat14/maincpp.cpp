/*

		 📚 Next Upgrade Challenges for Your Library Management System (Level 2)
done:		✅ 6. Due Dates & Overdue Check (build on what we discussed)
				When a user borrows a book, assign a due date (7 days later).
				Store this due date in the file too.
				Add a function bool isOverdue() in Book.
				Add a report option → “Show Overdue Books”.
				✨ Bonus: Highlight overdue books when listing borrowed ones.

done:		✅ 7. Fine System 💰
				Add a fine calculation: e.g. ₦100 per day late.
				Show in the overdue report: Book Title → Borrowed by John → Overdue by 3 days → Fine ₦300.

	
done:		✅ 8. User Management Upgrade
					Right now you just store borrower’s name. Upgrade it by:
					Creating a User class (userID, name).
					Store users in a vector.
					Borrow books using userID.
					Add report: “John Doe borrowed 3 books: [list titles]”.

half done:	✅ 9. Search & Reports Improvements
					Search by title, author, or year (not just name).
					Add report: “Most Borrowed Books” (count how many times each book was borrowed).

			✅ 10. Extra (Pro Mode 😎)
					Add password login for Librarian/Admin.
					Different menu for Admin (can add/update books) vs User (can only borrow/return).

					👉 Recommended Order:
					Due Dates (Overdue Check)
					Fine System
					User Management Upgrade
					Reports Improvements
					Admin/User Login (optional)

*/

#include<iostream>
#include <iomanip>
#include <vector>
#include <fstream>
#include <string>
#include<algorithm>
#include<sstream>
#include <cstdlib>
#include <ctime>
#include <set>
using namespace std;

//for the date and overdue;

class Date {
private:
	int Day, Month, Year;
	double Hour, Minutes, Seconds;
	//healper -) check leapyear
	bool isleadyear(int y)const {
		return(y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
	}
	//healper -) days in each month
	int days_in_month(int m, int y) {
		if (m == 2)return(y) ? 29 : 28;
		if (m == 4 || m == 9 || m == 11)return 30;
		return 31;
	}

public:
	string toString() const {
		ostringstream oss;
		oss << Day << "/" << Month << "/" << Year
			<< " " << setw(2) << setfill('0') << Hour
			<< ":" << setw(2) << Minutes
			<< ":" << setw(2) << Seconds;
		return oss.str();
	}

	struct Date() {
		//setting Default Date;
		time_t now = time(0);
		tm itm;
		localtime_s(&itm, &now);
		Day = itm.tm_mday;
		Month = 1 + itm.tm_mon;
		Year = 1900 + itm.tm_year;
	}
	 struct Date(int d, int m, int y) :Day(d), Month(m), Year(y) {}
	void display_date()const {
		cout << Day << "/" << Month << "/" << Year << endl;
	}
	void adddate(int n) {
		Day += n;
		while (Day > days_in_month(Month, Year)) {
			Day -= days_in_month(Month, Year);
			Month++;
			if (Month > 12) {
				Month = 1;
				Year++;
			}
		}
	}
	//compaision (for overdue date)
	bool operator<(const Date& other)const {
		if (Year != other.Year)return Year < other.Year;
		if (Month != other.Month)return Month < other.Month;
		return Day < other.Day;
	}
	int daysBetween(const Date& other) const {
		tm t1 = {};
		t1.tm_mday = Day;
		t1.tm_mon = Month - 1;  // tm months are 0–11
		t1.tm_year = Year - 1900;

		tm t2 = {};
		t2.tm_mday = other.Day;
		t2.tm_mon = other.Month - 1;
		t2.tm_year = other.Year - 1900;

		time_t time1 = mktime(&t1);
		time_t time2 = mktime(&t2);

		double seconds = difftime(time1, time2);
		return static_cast<int>(seconds / (60 * 60 * 24));
	}
};

//for the libary management;
class Book {
private:
	string Bookid;
	string title;
	string author;
	int year;
	bool isBorrowed;
	static set<string> usedid;
	string name;
	Date BorrowDate;
	Date Duedate;

	string generateBookID() {
		string prefix = "JK";
		string newID;
		do {
			int randomNum = rand() % 9000 + 1000; 
			newID = prefix + to_string(randomNum);
		} while (usedid.count(newID) > 0);

		usedid.insert(newID);
		return newID;
	}


public:
	Date getduedate()const { return Duedate; }
	int getyear() const { return year; }
	string gettitile()const { return  title; }
	string getauthor()const { return author; }

	Book() {
		Bookid = generateBookID();
		isBorrowed = false;
	}
	void setBookDta()
	{
		cin.ignore();
		cout << "Enter Book Title: ";
		getline(cin, title);


		cout << "Enter Book Author: ";
		getline(cin, author);

		cout << "Enter Year: ";
		cin >> year;
	}
	void displayBook()
	{
		cout << left << setw(20) << Bookid
			<< setw(20) << title
			<< setw(25) << author
			<< setw(25) << year
			<< setw(25) << (isBorrowed ? "yes" : "No")
			<< endl;


	}
	string getBookname()
	{

		return title;

	}
	string bookauthor()
	{
		return author;
	}
	int getbookyear()
	{
		return year;
	}
	string tofilestring() const
	{
		return Bookid + "|" + title + "|" + author + "|" + to_string(year) + "|" + to_string(isBorrowed);

	}
	void set_title(string newtitle) {
		title = newtitle;
	}
	void set_author(string newauthor) {
		author = newauthor;
	}
	void set_year(int newyear) {
		year = newyear;
	}
	string title2 = title;

	bool getBorrowStatus() {
		return isBorrowed;
	}
	void isborrowed() {
		if (!isBorrowed) {
			isBorrowed = true;
			cout << "Enter name: ";
			cin >> name;
			BorrowDate = Duedate;
			Date now;
			BorrowDate = now;
			 now.adddate(7);			
			cout << "Book " << title << " has been Borrowed Successfully by " << name << endl;
		}
		else {
			cout << "Sorry Book " << title << " has been Borrowed " << name << endl;
		}


	}
	void returnbook() {
		if (isBorrowed) {
			isBorrowed = false;
			cout << "Book " << title << " has been returned successfully!" << endl;
		}
		else {
			cout << "This Book Wasn't Borrowed" << endl;
		}
	}
	string tofile()const {
		return Bookid + '|' + title + '|' + author + '|' + to_string(year) + '|' + to_string(isBorrowed) +
			'|' + name + '|' + BorrowDate.toString() + '|' + Duedate.toString();

	}
	string loadstringfile(const string& line) {
		size_t pos1 = line.find('|');
		size_t pos2 = line.find('|', pos1 + 1);
		size_t pos3 = line.find('|', pos1 + pos2 + 1);

		Bookid = line.substr(0, pos1);
		title = line.substr(pos2 + 1, pos2 - pos1 - 1);
		author = line.substr(pos3 + pos2 + pos1 + 1, pos3 - pos2 - pos1 - 1);
		year = stoi(line.substr(pos3 + 1));
		isBorrowed = stoi(line.substr(pos3 + 1 + 1));
		return line;
	}
	int calculateFine() const {
		if (!isBorrowed) return 0;
		Date today;
		if (today < Duedate) return 0;  // not overdue yet

		int overdueDays = today.daysBetween(Duedate);
		return overdueDays * 100;  // ₦100 per day
	}

	bool isOverdue() const {
		if (!isBorrowed) return false;
		Date today;
		return today < Duedate;
		
	}

};


void savetofile(vector<Book>& books)
{
	ofstream file("Libary.txt");
	if (!file) {
		cout << "Unable to save file" << endl;
	}for (auto& s : books) {
		cout << s.tofilestring() << endl;
	}
	file.close();
	cout << "File saved Successfully!" << endl;


}
void loadfromfile(vector<Book>& books)
{
	ifstream file("Libary.txt");
	if (!file)
	{

		cout << "Error opening file for reading!" << endl;

	}

	string line;
	books.clear();
	while (getline(file, line))
	{
		if (!line.empty())
		{
			Book s;
			s.loadstringfile(line);
			books.push_back(s);
		}
	}
	file.close();
	cout << "File loaded successfully!" << endl;
}
bool bookExists(const vector<Book>& books, const string& title, const string& author) {
	for (const auto& b : books) {
		if (b.gettitile() == title && b.getauthor() == author) {
			return true;
		}
	}
	return false;
}

set<string> Book::usedid;
int main()
{
	/*
	adding the login details 
	if the user select 
	Add password login for Librarian/Admin.
	Different menu  
	Admin (can add/update books) 
	User (can only borrow/return).
	using the conditional statements..
	*/
	vector<Book> books;
	int choice;
	int borrowedCount = 0;

	int menu;
	cout << "---------------------Libary Menu--------------------" << endl;
	cout << "Select a Mode" << endl;
	cout << "1. Administration Menu" << endl;
	cout << "2. User Menu" << endl;
	cin >> menu;
	if (menu == 1)
	{
			string name2, password;
		cout << "Enter Name: ";
		cin >> name2;
		cout << "Enter Password: ";
		cin >> password;
		system("cls");
		cout << "Welcome Back, " << name2 << endl;
		


		

		do {
			cout << "1. Add New Book(s)\n";
			cout << "2. Dispaly all books \n";
			cout << "3. Search  Books \n";
			cout << "4. Update Books Info(title, Author, Year)\n";
			cout << "5. Save Libary Data\n";
			cout << "6. Load Libary Data\n";
			cout << "7. Books Report\n";
			cout << "8. Sort Books\n";
			cout << "9 Overdue Date\n";
			cout << "10. Exit\n";
			cin >> choice;
			if (choice == 1) {
				int book;
				cout << "How many books would you like to Enter: ";
				cin >> book;
				for (int i = 0; i < book; i++) {
					cout << "-------------Libary Management----------------\n";
					cout << "------------book " << i + 1 << " ----------------\n";

					Book s;
					s.setBookDta();
					if (bookExists(books, s.gettitile(), s.getauthor())) {
						cout << "Books Duplicate Detected" << ""
							<< s.gettitile() << " by " << s.getauthor()
							<< "Alredy Exists!" << endl;
					}
					else {
						books.push_back(s);
						cout << "Books Added Successfully!" << endl;

					}
				}

			}
			else if (choice == 2) {
				//display all books..
				cout << left << setw(20) << "Book ID"
					<< setw(20) << "Book Title"
					<< setw(25) << "Book Author"
					<< setw(25) << "Year Published"
					<< setw(25) << "Is Borrowed" << endl;
				cout << string(103, '-') << endl;
				for (auto& s : books) {
					s.displayBook();
					cout << endl;
				}



			}
			else if (choice == 3) {
				int search;
				cout << "Search Book by: " << endl;
				cout << "1. Book Name\n";
				cout << "2. Book Author\n";
				cout << "3. Book Year\n";
				cin >> search;
				if (search == 1) {
					bool found = false;
					string id;
					cout << "Enter book Name: ";
					cin >> id;
					for (auto& s : books) {
						if (id == s.getBookname()) {
							for (auto& st : books)
							{
								st.displayBook();
								break;
								cout << endl;
							}

						}
						if (!found)cout << "Book Not found!" << endl;
					}
				}
				else if (search == 2) {
					bool found = false;
					string getauthors;
					cout << "Enter Book Author: ";
					cin >> getauthors;
					for (auto& f : books) {
						if (getauthors == f.getauthor()) {
							f.displayBook();
							found == true;
							break;
							cout << endl;
						}
					}if (!found)cout << "Book Not found!" << endl;
				}
				else if (search == 3) {
					bool found = false;
					int getyears;
					cout << "Enter Year: ";
					cin >> getyears;
					for (auto& y : books) {
						if (getyears == y.getyear()) {
							y.displayBook();
							found = true;
							break;
							cout << endl;
						}
					}if (!found)cout << "Book Not Found!" << endl;
				}

			}
			else if (choice == 4) {
				//Update book info(title, author, year) 
				string id;
				cout << " Enter Book Name: ";
				cin >> id;
				bool found = false;
				for (auto& s : books) {
					if (id == s.getBookname()) {
						int answer;
						cout << "Updating Libary" << endl;
						cout << "1. Book Title" << endl;
						cout << "2. Book Author" << endl;
						cout << "3. Book Year" << endl;
						cin >> answer;
						if (answer == 1) {
							string newtitle;
							cout << "Enter New Book Title: ";
							cin >> newtitle;
							s.set_title(newtitle);
							cout << "Title Updated successfully!" << endl;
							break;
							cout << endl;
						}
						else if (answer == 2) {
							string newauthor;
							cout << "Enter the New Author: ";
							cin >> newauthor;
							s.set_author(newauthor);
							cout << "Author Updated Successfully!" << endl;
							break;
							cout << endl;
						}
						else if (answer == 3) {
							int newyear;
							cout << "Enter Year to be Updted: ";
							cin >> newyear;
							s.set_year(newyear);
							cout << "Year Updated Successfully!" << endl;
							break;
							cout << endl;
						}
					}
					if (!found)cout << "Book Not Found!" << endl;
				}


			}
			else if (choice == 5)
			{

				savetofile(books);
				cout << endl;


			}
			else if (choice == 6) {
				loadfromfile(books);
				cout << endl;

			}
			else if (choice == 7) {
				int option;
				cout << "Menu OPtion\n";
				cout << "1. Total Books\n";
				cout << "2. Avaliable Books\n";
				cout << "3. Borrowed Books\n";
				cin >> option;
				if (option == 1) {
					cout << "Total Books: " << books.size() << endl;

					for (auto& b : books) {
						if (b.getBorrowStatus()) borrowedCount++;
					}
				}
				else if (option == 2)
				{
					cout << "Avaliable Books: " << books.size() - borrowedCount << endl;
					for (int i = 0; i < books.size(); i++)
					{
						if (!books[i].getBorrowStatus())
						{
							cout << i + 1 << ", " << books[i].gettitile()
								<< "by " << books[i].getauthor() << endl;
						}


					}

				}
				else if (option == 3)
				{
					cout << "Borrowed Books: " << borrowedCount << endl;

					if (borrowedCount == 0) {
						cout << "No books have been borrowed yet." << endl;
					}
					else
					{
						for (int i = 0; i < books.size(); i++)
						{
							if (books[i].getBorrowStatus())
							{
								cout << books[i].gettitile()
									<< " by " << books[i].getauthor() << endl;
							}
						}
					}
				}
			}
			else if (choice == 8) {
				int option;
				cout << "Menu option\n1. sort Books by Title(A -> Z)\n 2. Sort by author\n 3. Sort by Year\n";
				cin >> option;
				if (option == 1) {
					//sorting by title..
					sort(books.begin(), books.end(),
						[](const Book& a, const Book& b) {
							return a.gettitile() < b.gettitile();
						});
					for (auto& s : books) {
						s.displayBook();
					}

				}
				else if (option == 2) {
					//sorting by Books Author
					sort(books.begin(), books.end(),
						[](const Book& c, const Book& d) {
							return c.getauthor() < d.getauthor();
						});

				}
				else if (option == 3) {
					//sorting by year
					sort(books.begin(), books.end(),
						[](const Book& e, const Book& f) {
							return e.getyear() > f.getyear();
						});
					for (auto& sf : books) {
						sf.displayBook();
					}

				}

			}
			else if (choice == 9) {
				cout << "Overdue Report!" << endl;
				bool found = false;
				for (auto& f : books) {
					if (f.isOverdue()) {
						found == true;
						cout << f.gettitile() << " by " << f.getauthor()
							<< " Borrowed by -> " << f.getBookname()
							<< " Due on " << f.getduedate().toString() << endl;

						cout << " Book is overdue! Fine: ₦" << f.calculateFine() << endl;

					}

					if (!found)cout << "No Overdue Books\n";

				}
			}
		} while (choice != 10);


	}
	else if (menu == 2)
	{
		string name2, password;
		cout << "Enter Name: ";
		cin >> name2;
		cout << "Enter Password: ";
		cin >> password;
		system("cls");
		cout << name2;
		do {
			cout << "1. Dispaly all books \n";
			cout << "2. Search  Books \n";
			cout << "3. Borrow / return Book\n";
			cout << "4. Load Books\n";
			cout << "5. Sort Books\n";
			cout << "6. Exit\n";
			cin >> choice;
			 if (choice == 1) {
				//display all books..
				cout << left << setw(20) << "Book ID"
					<< setw(20) << "Book Title"
					<< setw(25) << "Book Author"
					<< setw(25) << "Year Published"
					<< setw(25) << "Is Borrowed" << endl;
				cout << string(103, '-') << endl;
				for (auto& s : books) {
					s.displayBook();
					cout << endl;
				}



			 }
			else if (choice == 2) {
				int search;
				cout << "Search Book by: " << endl;
				cout << "1. Book Name\n";
				cout << "2. Book Author\n";
				cout << "3. Book Year\n";
				cin >> search;
				if (search == 1) {
					bool found = false;
					string id;
					cout << "Enter book Name: ";
					cin >> id;
					for (auto& s : books) {
						if (id == s.getBookname()) {
							for (auto& st : books)
							{
								st.displayBook();
								break;
								cout << endl;
							}

						}
						if (!found)cout << "Book Not found!" << endl;
					}
				}
				else if (search == 2) {
					bool found = false;
					string getauthors;
					cout << "Enter Book Author: ";
					cin >> getauthors;
					for (auto& f : books) {
						if (getauthors == f.getauthor()) {
							f.displayBook();
							found == true;
							break;
							cout << endl;
						}
					}if (!found)cout << "Book Not found!" << endl;
				}
				else if (search == 3) {
					bool found = false;
					int getyears;
					cout << "Enter Year: ";
					cin >> getyears;
					for (auto& y : books) {
						if (getyears == y.getyear()) {
							y.displayBook();
							found = true;
							break;
							cout << endl;
						}
					}if (!found)cout << "Book Not Found!" << endl;
				}

			}
			else if (choice == 3)
			{
				bool  found = false;
				string  id;
				cout << "Enter Book Name: ";
				cin >> id;
				for (auto& s : books) {
					if (id == s.getBookname()) {
						int book;
						cout << "Would you like to Return/Borrow book" << endl;
						cout << "1. Borrow Book" << endl;
						cout << "2. Return Book" << endl;
						bool found = false;
						cin >> book;
						if (book == 1) {
							s.isborrowed();
							break;
						}
						else  if (book == 2) {
							s.returnbook();
							break;
						}
					}
					if (!found)cout << "Book Not Avalaible!" << endl;
				}

			}
			else if (choice == 4) {
				loadfromfile(books);
				cout << endl;

			}
			else if (choice == 5) {
				int option;
				cout << "Menu option\n1. sort Books by Title(A -> Z)\n 2. Sort by author\n 3. Sort by Year\n";
				cin >> option;
				if (option == 1) {
					//sorting by title..
					sort(books.begin(), books.end(),
						[](const Book& a, const Book& b) {
							return a.gettitile() < b.gettitile();
						});
					for (auto& s : books) {
						s.displayBook();
					}

				}
				else if (option == 2) {
					//sorting by Books Author
					sort(books.begin(), books.end(),
						[](const Book& c, const Book& d) {
							return c.getauthor() < d.getauthor();
						});

				}
				else if (option == 3) {
					//sorting by year
					sort(books.begin(), books.end(),
						[](const Book& e, const Book& f) {
							return e.getyear() > f.getyear();
						});
					for (auto& sf : books) {
						sf.displayBook();
					}

				}

			}
		} while (choice != 6);


	}
	else {
		cout << "Invalid Choice" << endl;
	}
	



}
