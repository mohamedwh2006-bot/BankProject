#include <iostream>
#include <string>
#include <vector>
using namespace std;

class BankAccount
{
private:
    double Balance;
    string OwnerName;
    int AccountNo;

public:
    static int Id;
    BankAccount()
    {
        Balance = 0;
        OwnerName = "Unknown";
        AccountNo = ++Id;
    }
    BankAccount(double B, string O)
    {
        Balance = B;
        OwnerName = O;
        AccountNo = ++Id;
    }
    void showInfo() const
    {
        cout << "Balance: " << Balance << endl;
        cout << "Owner: " << OwnerName << endl;
        cout << "Account No: " << AccountNo << endl;
    }
    void deposit(double amount)
    {
        if (amount > 0)
            Balance += amount;
        cout << "Deposit successful. New balance: " << Balance << endl;
    }
    void withdraw(double amount)
    {
        if (amount > Balance)
            cout << "Not enough balance!\n";
        else if (amount > 0)
        {
            Balance -= amount;
            cout << "Withdraw successful. New balance: " << Balance << endl;
        }
    }
    int getAccountNo() const { return AccountNo; }
    string getOwnerName() const { return OwnerName; }
    double getAccountBalance() const { return Balance; }
};

int BankAccount::Id = 0;

int main()
{
    cout << "\n=====================================================\n";
    cout << "\n=================Welcome To The Bank=================\n";
    cout << "\n=====================================================\n";

    int choose;
    vector<BankAccount> Objects;

    do
    {
        cout << "\nChoose What You Want To Do\n";
        cout << "1. For Create New Account\n";
        cout << "2. For LogIn To Your Account\n";
        cout << "3. Exit\n";
        cin >> choose;

        switch (choose)
        {
        case 1:
        {
            string name;
            double balance;
            cout << "\nPlease Enter Your Name And Balance (Name Balance): ";
            cin >> name >> balance;
            BankAccount NewAccount(balance, name);
            Objects.push_back(NewAccount);
            break;
        }
        case 2:
        {
            cout << "Welcome!\n";
            cout << "Please Enter Your Account Id (Account No): ";
            int No;
            cin >> No;

            int index = -1;
            bool found = false;
            for (int i = 0; i < Objects.size(); i++)
            {
                if (Objects[i].getAccountNo() == No)
                {
                    found = true;
                    index = i;
                    break;
                }
            }

            if (!found)
            {
                cout << "Account not found!\n";
            }
            else
            {
                cout << "Welcome back, " << Objects[index].getOwnerName() << "!\n";

                int UserChooseInObject;
                do
                {
                    cout << "\nPlease Choose What You Want To Do:\n";
                    cout << "1. Check Your Information\n";
                    cout << "2. Deposit\n";
                    cout << "3. Withdraw\n";
                    cout << "4. Exit\n";
                    cin >> UserChooseInObject;

                    if (UserChooseInObject == 1)
                    {
                        Objects[index].showInfo();
                    }
                    else if (UserChooseInObject == 2)
                    {
                        double amount;
                        cout << "Enter amount to deposit: ";
                        cin >> amount;
                        Objects[index].deposit(amount);
                    }
                    else if (UserChooseInObject == 3)
                    {
                        double amount;
                        cout << "Enter amount to withdraw: ";
                        cin >> amount;
                        Objects[index].withdraw(amount);
                    }
                    else if (UserChooseInObject == 4)
                    {
                        cout << "Logging out...\n";
                    }
                    else
                    {
                        cout << "Invalid input!\n";
                    }

                } while (UserChooseInObject != 4);
            }

            break;
        }
        case 3:
            cout << "Thank you for using the bank!\n";
            break;
        default:
            cout << "Invalid Input! Please Choose 1 - 3\n";
            break;
        }

    } while (choose != 3);

    return 0;
}
