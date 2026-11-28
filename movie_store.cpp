#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

const int maxmovies = 100;
const int maxcustomers = 100;
int moviescount = 0;
int customercount = 0;

struct date
{
    int day, month, year;
};

struct movie
{
    int movieId;
    string moviename;
    bool isrented;
    int rentcount = 0;
    date dreturn;
    date ddue;
    double rentfee;
    double overduefee;
    double totalRate = 0;
    double averageRate = 0;
    int rateCount = 0;
} mov[maxmovies];

struct customer
{
    int id;
    string name;
    int rentedByCust = 0;
    int rentedmovie[maxmovies];
} cust[maxcustomers];

void addmovie(movie mov[], int& moviescount);
void listcustomers(customer cust[]);
void listmovies(movie mov[]);
void addcustomer(customer cust[], int& customercount);
void rentmovie();
void listrentedmovies();
void showmostrented();
void returnmovie();
double calculatefees();
void rateMovie(movie mov[]);
void listRatedMovies();
void topCustomers();
void summaryOverdueAccounts();
void saveDataToFiles();
void loadDataFromFiles();
void menu();

int main()
{
    loadDataFromFiles();
    menu();
}
void saveDataToFiles()
{
    ofstream movieFile("movies.txt");
    for (int i = 0; i < moviescount; i++)
    {
        movieFile << mov[i].movieId << endl;
        movieFile << mov[i].moviename << endl;
        movieFile << mov[i].rentfee << endl;
        movieFile << mov[i].overduefee << endl;
        movieFile << mov[i].isrented << endl;
        movieFile << mov[i].rentcount << endl;
        movieFile << mov[i].ddue.day << " " << mov[i].ddue.month << " " << mov[i].ddue.year << endl;
        movieFile << mov[i].dreturn.day << " " << mov[i].dreturn.month << " " << mov[i].dreturn.year << endl;
        movieFile << mov[i].totalRate << endl;
        movieFile << mov[i].rateCount << endl;
    }
    movieFile.close();

    ofstream customerFile("customers.txt");
    for (int i = 0; i < customercount; i++)
    {
        customerFile << cust[i].id << endl;
        customerFile << cust[i].name << endl;
        customerFile << cust[i].rentedByCust << endl;
        for (int j = 0; j < cust[i].rentedByCust; j++)
        {
            customerFile << cust[i].rentedmovie[j];
            if (j != cust[i].rentedByCust - 1)
                customerFile << " ";
        }
        customerFile << endl;
    }
    customerFile.close();
}

void loadDataFromFiles()
{
    ifstream movieFile("movies.txt");
    while (movieFile >> mov[moviescount].movieId)
    {
        movieFile.ignore();
        getline(movieFile, mov[moviescount].moviename);
        movieFile >> mov[moviescount].rentfee;
        movieFile >> mov[moviescount].overduefee;
        movieFile >> mov[moviescount].isrented;
        movieFile >> mov[moviescount].rentcount;
        movieFile >> mov[moviescount].ddue.day >> mov[moviescount].ddue.month >> mov[moviescount].ddue.year;
        movieFile >> mov[moviescount].dreturn.day >> mov[moviescount].dreturn.month >> mov[moviescount].dreturn.year;
        movieFile >> mov[moviescount].totalRate;
        movieFile >> mov[moviescount].rateCount;
        mov[moviescount].averageRate = (mov[moviescount].rateCount > 0) ? mov[moviescount].totalRate / mov[moviescount].rateCount : 0;
        moviescount++;
    }
    movieFile.close();

    ifstream customerFile("customers.txt");
    while (customerFile >> cust[customercount].id)
    {
        customerFile.ignore();
        getline(customerFile, cust[customercount].name);
        customerFile >> cust[customercount].rentedByCust;
        for (int j = 0; j < cust[customercount].rentedByCust; ++j)
        {
            customerFile >> cust[customercount].rentedmovie[j];
        }
        customerFile.ignore();
        customercount++;
    }
    customerFile.close();
}

void addmovie(movie mov[], int& moviescount)
{
    int newId;
    bool exists;
    cout << "enter movie name:\n";
    cin.ignore();
    getline(cin, mov[moviescount].moviename);
    do {
        exists = false;
        cout << "enter movie id:";
        cin >> newId;
        for (int i = 0;i < moviescount;i++) {
            if (mov[i].movieId == newId) {
                cout << "This movie ID already exists!Please enter different ID\n";
                exists = true;
                break;
            }
        }
    } while (exists);
    mov[moviescount].movieId = newId;
    cout << "enter rentfee:\n";
    cin >> mov[moviescount].rentfee;
    cout << "enter overdue fee:\n";
    cin >> mov[moviescount].overduefee;

    mov[moviescount].isrented = false;
    moviescount++;
    cout << "movie added successfully!\n";
}



void listcustomers(customer cust[])
{
    for (int i = 0; i < customercount; i++)
    {
        cout << "Customer Name : " << cust[i].name << endl;
        cout << "Customer ID : " << cust[i].id << endl;
    }
}

void listmovies(movie mov[])
{
    cout << "Movie ID\tMovie Name\tRent Fee\tStatus" << endl;
    cout << "------------------------------------------------------------\n";
    for (int i = 0; i < moviescount; i++)
    {
        cout << mov[i].movieId << "\t\t"
            << mov[i].moviename << "\t\t"
            << mov[i].rentfee << "\t\t"
            << (mov[i].isrented ? "Rented" : "Not Rented") << endl;
    }
}

void addcustomer(customer cust[], int& customercount)
{
    int NewId;
    bool IFexists;
    do {
        IFexists = false;
        cout << "please enter id:\n";
        cin >> NewId;
        for (int i = 0;i < customercount;i++) {
            if (cust[i].id == NewId) {
                cout << "This customer ID already exists!!Please enter a new ID!\n";
                IFexists = true;
                break;
            }
        }
    } while (IFexists);
   
    cust[customercount].id = NewId;
    cout << "please enter customer name:\n";
    cin.ignore();
    getline(cin, cust[customercount].name);

    cust[customercount].rentedByCust = 0;
    customercount++;
    cout << "customer added successfullly!\n";
}

void rentmovie()
{
    int cusId, searchMovieId;
    cout << "Enter customer ID:" << endl;
    cin >> cusId;
    cout << "Enter movie ID:" << endl;
    cin >> searchMovieId;

    for (int i = 0; i < customercount; i++)
    {
        if (cusId == cust[i].id)
        {
            for (int j = 0; j < moviescount; j++)
            {
                if (searchMovieId == mov[j].movieId && !mov[j].isrented)
                {
                    cout << "THE PRICE OF THE MOVIE IS :" << mov[j].rentfee << endl;
                    mov[j].isrented = true;
                    cust[i].rentedmovie[cust[i].rentedByCust++] = searchMovieId;
                    mov[j].rentcount++;
                    cout << "ENTER THE DUE-DATE(dd/mm/yyyy):" << endl;
                    cin >> mov[j].ddue.day >> mov[j].ddue.month >> mov[j].ddue.year;
                    cout << "THE MOVIE IS RENTED SUCCESFULLY" << endl;
                    return;
                }
            }
            cout << "THE MOVIE IS ALREADY RENTED OR NOT FOUND" << endl;
            return;
        }
    }
    cout << "THE CUSTOMER NOT FOUND!!!" << endl;
}

void listrentedmovies()
{
    cout << "\n--- List of Rented Movies ---\n";
    bool isrented = false;
    for (int i = 0; i < moviescount; i++)
    {
        if (mov[i].isrented)
        {
            cout << "Movie Name: " << mov[i].moviename << endl;
            cout << "Movie ID: " << mov[i].movieId << endl;
            cout << "DUE-DATE: " << mov[i].ddue.day << "/" << mov[i].ddue.month << "/" << mov[i].ddue.year << endl;

            cout << "Rent Fee: $" << mov[i].rentfee << endl;
            cout << "Overdue Fee: $" << mov[i].overduefee << endl;
            if (mov[i].rateCount > 0)
            {
                cout << "Average Rating: " << mov[i].averageRate << endl;
            }
            else
            {
                cout << "Movie is not rated yet, Be the first to rate this movie" << endl;
            }
            cout << "----------------------------------\n";
            isrented = true;
        }
    }
    if (!isrented)
        cout << "No movies are currently rented.\n"
        << endl;
}

double calculatefees(const movie& m)
{
    if (m.dreturn.year > m.ddue.year ||
        (m.dreturn.year == m.ddue.year && m.dreturn.month > m.ddue.month) ||
        (m.dreturn.year == m.ddue.year && m.dreturn.month == m.ddue.month && m.dreturn.day > m.ddue.day))
    {
        return m.rentfee + m.overduefee;
    }
    else
    {
        return m.rentfee;
    }
}

void showmostrented()
{
    int n = 5;
    movie sort[maxmovies];
    for (int i = 0; i < moviescount; i++)
    {
        sort[i] = mov[i];
    }
    for (int i = 0; i < moviescount - 1; i++)
    {
        for (int j = i + 1; j < moviescount; j++)
        {
            if (sort[i].rentcount < sort[j].rentcount)
                swap(sort[i], sort[j]);
        }
    }
    cout << "Top " << n << " most rented movies\n";
    for (int i = 0; i < moviescount && i < n; i++)
    {
        cout << i + 1 << "_" << sort[i].moviename << " [rented " << sort[i].rentcount << " times]\n";
    }
}

void returnmovie()
{
    int movieID;
    cout << "ENTER MOVIE ID TO RETURN:" << endl;
    cin >> movieID;
    for (int i = 0; i < moviescount; i++)
    {
        if (movieID == mov[i].movieId && mov[i].isrented)
        {
            mov[i].isrented = false;
            cout << "ENTER THE RETURN DATE:" << endl;
            cin >> mov[i].dreturn.day >> mov[i].dreturn.month >> mov[i].dreturn.year;
            double Total = calculatefees(mov[i]);
            cout << "Total fees = $" << Total << endl;
            return;
        }
    }
    cout << "MOVIE ID IS NOT AVAILABLE" << endl;
}

void summaryOverdueAccounts()
{
    cout << "\n--- Summary of Overdue Accounts ---\n";
    bool found = false;

    date today;
    cout << "Enter today's date (dd mm yyyy): ";
    cin >> today.day >> today.month >> today.year;

    for (int i = 0; i < customercount; i++)
    {
        bool hasOverdue = false;
        for (int j = 0; j < cust[i].rentedByCust; j++)
        {
            int movieId = cust[i].rentedmovie[j];

            for (int k = 0; k < moviescount; k++)
            {
                if (mov[k].movieId == movieId && mov[k].isrented)
                {
                    if ((today.year > mov[k].ddue.year) ||
                        (today.year == mov[k].ddue.year && today.month > mov[k].ddue.month) ||
                        (today.year == mov[k].ddue.year && today.month == mov[k].ddue.month && today.day > mov[k].ddue.day))
                    {
                        if (!hasOverdue)
                        {
                            cout << "\nCustomer ID: " << cust[i].id << endl;
                            cout << "Customer Name: " << cust[i].name << endl;
                            hasOverdue = true;
                            found = true;
                        }
                        cout << "  - Overdue Movie: " << mov[k].moviename
                            << " (Due: " << mov[k].ddue.day << "/" << mov[k].ddue.month << "/" << mov[k].ddue.year << ")\n";
                    }
                }
            }
        }
    }

    if (!found)
    {
        cout << "No overdue accounts found.\n";
    }
}

void rateMovie(movie mov[])
{

    int movieId;
    int rate;
    bool found = false;
    cout << "Enter The Movie id: ";
    cin >> movieId;
    for (int i = 0; i < moviescount; i++)
    {
        if (mov[i].movieId == movieId)
        {
            found = true;
            cout << "Rate the movie (1-10): ";
            cin >> rate;
            if (rate < 1 || rate > 10)
            {
                cout << "Invalid rate. Must be between 1 and 10." << endl;
                return;
            }
            mov[i].totalRate += rate;
            mov[i].rateCount++;
            mov[i].averageRate = mov[i].totalRate / mov[i].rateCount;
            cout << "The Average Rating of this Movie is: " << mov[i].averageRate;
            return;
        }
    }
    if (!found)
    {
        cout << "MOVIE IS NOT FOUND!";
    }
}
void listRatedMovies()
{
    bool found = false;
    cout << "\t RATED MOVIES: ";
    cout << "\t**\n";
    for (int i = 0; i < moviescount; i++)
    {
        if (mov[i].rateCount > 0)
        {
            cout << "\t #" << mov[i].moviename << "-> Rated " << mov[i].averageRate << "/10 \n"
                << endl;
            found = true;
        }
    }
    if (!found)
    {
        cout << "NO MOVIES have BEEN RATED YET!";
    }
}
void topCustomers()
{
    cout << "\tOUR TOP 3 CUSTOMERS: " << endl;
    cout << "\t**\n";
    if (customercount == 0)
    {
        cout << "NO CUSTOMERS FOUND!";
        return;
    }
    int tempCust[maxcustomers];
    for (int i = 0; i < customercount; i++)
    {
        tempCust[i] = cust[i].rentedByCust;
    }
    for (int rank = 1; rank <= 3 && rank <= customercount; rank++)
    {
        int topIndex = -1;
        for (int i = 0; i < customercount; i++)
        {
            if (tempCust[i] >= 0 && (topIndex == -1 || tempCust[i] > tempCust[topIndex]))

            {

                topIndex = i;
            }
        }
        if (topIndex != -1)
            cout << rank << "." << cust[topIndex].name << " (Rented: " << cust[topIndex].rentedByCust << " Movies)\n";
        tempCust[topIndex] = -1;
    }
}

void menu()
{
    int number;
    char answer;
    cout << "\t\t\tWELCOME TO OUR MOVIE STORE\n";
    cout << "\t\t\t===========================\n";

    do
    {
        cout << "\n1. Add New Customer\n2. Add New Movie\n3. Rent a Movie\n4. Return a Movie\n5. Rate a movie\n"
            << "6. List All Movies\n7. List Most Rented Movies\n"
            << "8. List Customers\n9. List Rented Movies\n10.List Top Customers\n"
            << "11. List Rated Movies\n12.Summary of Overdue Accounts\n"
            << endl;

        while (true)
        {
            cout << "Please Enter Your Choice: ";
            cin >> number;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input! Please enter a valid number.\n";
            }
            else
            {
                break;
            }
        }

        switch (number)
        {
        case 1:
            addcustomer(cust, customercount);
            break;
        case 2:
            addmovie(mov, moviescount);
            break;
        case 3:
            rentmovie();
            break;
        case 4:
            returnmovie();
            break;
        case 5:
            rateMovie(mov);
            break;
        case 6:
            listmovies(mov);
            break;
        case 7:
            showmostrented();
            break;
        case 8:
            listcustomers(cust);

            break;
        case 9:
            listrentedmovies();
            break;
        case 10:
            topCustomers();
            break;
        case 11:
            listRatedMovies();
            break;
        case 12:
            summaryOverdueAccounts();

            break;
        default:
            cout << "Invalid Choice!\n";
            break;
        }

        cout << "Do Another Operation? (y/n): ";
        cin >> answer;
    } while (answer == 'y' || answer == 'Y');
    saveDataToFiles();
    cout << "Data saved succefully!\n";
    cout << "THANK YOU!!!<3\n";
}
