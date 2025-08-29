#include <iostream>
#include <vector>
#include <string>
using namespace std;


class Transaction
{
public:
    string type;
    double amount;
    string details;

    Transaction(string t, double a, string d)
    {
        type = t;
        amount = a;
        details = d;
    }

    void display()
    {
        cout << "Type: " << type << ", Amount: " << amount << ", Details: " << details << endl;
    }
};

class Customer
{
public:
    int customerID;
    string name;

    Customer(int id, string n)
    {
        customerID = id;
        name = n;
    }
};

class Account
{
public:
    int accountNumber;
    double balance;
    Customer owner;
    vector<Transaction> history;

    Account(int accNo, double initialDeposit, Customer c)
        : owner(c)
    {
        accountNumber = accNo;
        balance = initialDeposit;
        history.push_back(Transaction("Deposit", initialDeposit, "Initial Deposit"));
    }

    void deposit(double amount)
    {
        balance += amount;
        history.push_back(Transaction("Deposit", amount, "Cash Deposit"));
    }

    void withdraw(double amount)
    {
        if (amount <= balance)
        {
            balance -= amount;
            history.push_back(Transaction("Withdrawal", amount, "Cash Withdrawal"));
        }
        else
        {
            cout << "Insufficient balance!" << endl;
        }
    }

    void transfer(Account &to, double amount)
    {
        if (amount <= balance)
        {
            balance -= amount;
            to.balance += amount;
            history.push_back(Transaction("Transfer", amount, "To Account " + to_string(to.accountNumber)));
            to.history.push_back(Transaction("Transfer", amount, "From Account " + to_string(accountNumber)));
        }
        else
        {
            cout << "Insufficient balance for transfer!" << endl;
        }
    }

    void displayInfo()
    {
        cout << "\n--- Account Information ---\n";
        cout << "Account Number: " << accountNumber << "\nCustomer ID: " << owner.customerID << "\nCustomer Name: " << owner.name << "\nBalance: " << balance << endl;
    }

    void showTransactions()
    {
        cout << "\nTransaction History for Account " << accountNumber << ":\n";
        for (auto &t : history)
        {
            t.display();
        }
    }
};

int main()
{
    vector<Account> accounts;
    int choice;
    bool exit = false;

    while (!exit)
    {
        cout << "\n--- Vansh's Banking System Menu ---\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer\n";
        cout << "5. View Account Info\n";
        cout << "6. View Transactions\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int id, accNo;
            string name;
            double deposit;
            cout << "Enter Customer ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Customer Name: ";
            getline(cin, name);
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter Initial Deposit: ";
            cin >> deposit;
            Customer c(id, name);
            accounts.push_back(Account(accNo, deposit, c));
            cout << "Account created successfully!\n";
            break;
        }
        case 2:
        {
            int accNo;
            double amount;
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter Amount to Deposit: ";
            cin >> amount;
            bool found = false;
            for (auto &acc : accounts)
            {
                if (acc.accountNumber == accNo)
                {
                    acc.deposit(amount);
                    cout << "Deposit successful!\n";
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "Account not found!\n";
            break;
        }
        case 3:
        {
            int accNo;
            double amount;
            cout << "Enter Account Number: ";
            cin >> accNo;
            cout << "Enter Amount to Withdraw: ";
            cin >> amount;
            bool found = false;
            for (auto &acc : accounts)
            {
                if (acc.accountNumber == accNo)
                {
                    acc.withdraw(amount);
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "Account not found!\n";
            break;
        }
        case 4:
        {
            int fromAcc, toAcc;
            double amount;
            cout << "Enter Your Account Number: ";
            cin >> fromAcc;
            cout << "Enter Receiver's Account Number: ";
            cin >> toAcc;
            cout << "Enter Amount to Transfer: ";
            cin >> amount;

            Account *from = nullptr, *to = nullptr;
            for (auto &acc : accounts)
            {
                if (acc.accountNumber == fromAcc)
                    from = &acc;
                if (acc.accountNumber == toAcc)
                    to = &acc;
            }
            if (from && to)
            {
                from->transfer(*to, amount);
                cout << "Transfer successful!\n";
            }
            else
            {
                cout << "One or both accounts not found!\n";
            }
            break;
        }
        case 5:
        {
            int accNo;
            cout << "Enter Account Number: ";
            cin >> accNo;
            bool found = false;
            for (auto &acc : accounts)
            {
                if (acc.accountNumber == accNo)
                {
                    acc.displayInfo();
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "Account not found!\n";
            break;
        }
        case 6:
        {
            int accNo;
            cout << "Enter Account Number: ";
            cin >> accNo;
            bool found = false;
            for (auto &acc : accounts)
            {
                if (acc.accountNumber == accNo)
                {
                    acc.showTransactions();
                    found = true;
                    break;
                }
            }
            if (!found)
                cout << "Account not found!\n";
            break;
        }
        case 0:
            exit = true;
            cout << "Thank you for using the Vansh's Banking System!\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
        }
    }

    return 0;
}
