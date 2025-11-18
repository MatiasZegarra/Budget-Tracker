#include<iostream>
#include<string>
#include<iomanip>
#include<vector>
using namespace std;



class BudgetTracker
{
public:
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Constructor
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

  BudgetTracker(const string& Description = "", const double Income= 0,
		 const double Expense= 0, double Amount= 0, const string& Category = "")
  {
    setIncome(Income);
    setExpense(Expense);
    if(!Description.empty ())
      {
	setDescription(Description);
	setAmount(Amount);
	setCategory(Category);
	isIncome.push_back(Amount >= 0);
      }
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Setters and Getters
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

  void setDescription (const string& Description)
  {
      if (Description.length() > 15) 
        {
            cout << "Description too long, truncating to 15 characters."<<"\n";
	    cout<<endl;
        }
        description.push_back(Description.substr(0, 15));
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  string getDescription (size_t index) const
  {
    return description[index];
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  void setIncome (const double Income)
  {
      income = Income;
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  double getIncome () const
  {
    return income;
  }

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  void setAmount (double Amount)
  {
    if (Amount > -1)
      amount.push_back (Amount);
    else
      {
	amount.push_back(0);
	cout << "Invalid Amount. Amount set to 0 " << endl;
	cout<<endl;
      }
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  double getAmount (size_t index) const
  {
    return amount[index];
  }

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  void setExpense (const double Expense)
  {
      expense = Expense;
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  double getExpense () const
  {
    return expense;
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  void setCategory (const string& Category)
  {
    if (Category.length() > 15) {
            cout << "Category too long, truncating to 15 characters." << "\n";
            cout << endl;
        }
        category.push_back(Category.substr(0, 15)); 
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  string getCategory (size_t index) const
  {
    return category[index];
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//Member fuctions implementation
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

  void plusIncome (const string& descriptions, double amounts,
		   const string& categories)
  {
    setDescription(descriptions);
    setAmount(amounts);
    setCategory(categories);
    isIncome.push_back(true);
    income += amounts;
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  void plusExpense(const string& descriptions, double amounts,
		    const string& categories)
  {
    setDescription(descriptions);
    setAmount(amounts);
    setCategory(categories);
    isIncome.push_back (false);
    expense += amounts;
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  double getBalance() const
  {
    return income - expense;
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  void displayTransactions() const
  {
    cout << "\nTransactions:\n";
    cout << setw(20) << "Description" << setw(10) << "Amount" << setw(15)
      << "Category" << "\n";
    cout <<
      "===================================================================\n";
    for(size_t i = 0; i < description.size(); ++i)
      {
	cout << setw(20) << getDescription(i)
	  << setw(10) << getAmount(i)
	  << setw(15) << getCategory(i)
	  << setw(10) << "\n";
      }
    cout << "\n";
  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

  void viewBalance () const
  {
    cout << "================================================";
    cout << "\nTotal Income: $" << income << endl;
    cout << "Total Expenses: $" << expense << endl;
    cout << "Remaining Balance: $" << getBalance () << endl;
    cout << "================================================\n";

  }
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

private:
  vector<string> description;
  vector<string> category;
  vector<double> amount;
  vector<bool> isIncome;
  double income;
  double expense;
};


int
main ()
{
  BudgetTracker trans;
  int choice;

  do
    {
      cout<<endl;
      cout << "========== MENU ==========" << endl;
      cout << "1. Add Income " << endl;
      cout << "2. Add Expense " << endl;
      cout << "3. View Balance " << endl;
      cout << "4. Display Transactions " << endl;
      cout << "5. Exit " << endl;
      cout << "==========================" << endl;
      cin >> choice;
      cin.ignore();
      switch (choice){

	case 1:
         {
	  string description, category;
	  double amount;

	  cout << "Enter description: ";
	  getline(cin, description);
        

	  cout << "Enter amount: ";
	  cin >> amount;
	  cin.ignore();
          

	  cout << "Enter category: ";
	  getline(cin, category);

	  trans.plusIncome(description, amount, category);
	  break;
         }
	case 2:
         {
	  string description, category;
	  double amount;

	  cout << "Enter description: ";
	  getline(cin, description);
          

	  cout << "Enter amount: ";
	  cin >> amount;
      	  cin.ignore();
          

	  cout << "Enter category: ";
	  getline(cin, category);

	  trans.plusExpense(description, amount, category);
	  break;
         }
	case 3:
	  trans.viewBalance ();
	  break;
	case 4:
	  trans.displayTransactions ();
	  break;
	case 5:
	  cout << "Exiting the program. GoodBye!" << endl;
	  break;
	default:
	  cout << "Invalid Option. Please try again. " << endl;
	  break;
	}

    }
  while (choice != 5);


}
