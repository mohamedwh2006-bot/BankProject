#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

class BankAccount
{
private:
    double Balance;
    string OwnerName;
    string UserName;
    string Password;
    int AccountNo;

public:
    static int Id;

    BankAccount()
    {
        Balance = 0;
        OwnerName = "Unknown";
        UserName = "";
        Password = "";
        AccountNo = ++Id;
    }

    BankAccount(double b, string n, string u, string p)
    {
        Balance = b;
        OwnerName = n;
        UserName = u;
        Password = p;
        AccountNo = ++Id;
    }

    double getBalance() const { return Balance; }
    string getName() const { return OwnerName; }
    string getUserName() const { return UserName; }
    string getPassword() const { return Password; }

    void deposit(double amount) { Balance += amount; }

    void withdraw(double amount)
    {
        if (amount > Balance)
            cout << "No Enough Money In The Account\n";
        else
            Balance -= amount;
    }
};

int BankAccount::Id = 0;

// Functions
void LoadUsersFromFile(vector<BankAccount> &users);
void SaveAllUsersToFile(const vector<BankAccount> &users);
int Login(const vector<BankAccount> &users);
void Register(vector<BankAccount> &users);
void ForgotPassword();

int main()
{
    vector<BankAccount> users;
    LoadUsersFromFile(users);

    int choice;
    do
    {
        cout << "\n================= Bank System =================\n";
        cout << "1) Login\n";
        cout << "2) Register\n";
        cout << "3) Forgot Password\n";
        cout << "4) Exit\n";
        cout << "Choose: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int index = Login(users);
            if (index == -1)
                break;

            BankAccount &acc = users[index];
            int logChoice;

            do
            {
                cout << "\nWelcome " << acc.getName() << "\n";
                cout << "1) Show Balance\n";
                cout << "2) Deposit\n";
                cout << "3) Withdraw\n";
                cout << "4) Logout\n";
                cout << "Choose: ";
                cin >> logChoice;

                switch (logChoice)
                {
                case 1:
                    cout << "Your Balance: " << acc.getBalance() << endl;
                    break;

                case 2:
                {
                    double amount;
                    cout << "Amount to deposit: ";
                    cin >> amount;
                    if (amount > 0)
                    {
                        acc.deposit(amount);
                        SaveAllUsersToFile(users);
                        cout << "Done! New Balance: " << acc.getBalance() << endl;
                    }
                    else
                        cout << "Invalid amount!\n";
                    break;
                }

                case 3:
                {
                    double amount;
                    cout << "Amount to withdraw: ";
                    cin >> amount;
                    if (amount > 0)
                    {
                        acc.withdraw(amount);
                        SaveAllUsersToFile(users);
                        cout << "New Balance: " << acc.getBalance() << endl;
                    }
                    else
                        cout << "Invalid amount!\n";
                    break;
                }

                case 4:
                    cout << "Logged out.\n";
                    break;

                default:
                    cout << "Invalid choice!\n";
                }

            } while (logChoice != 4);

            break;
        }

        case 2:
            Register(users);
            break;

        case 3:
            ForgotPassword();
            break;

        case 4:
            cout << "Goodbye 👋\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}

// ================= Functions =================

void LoadUsersFromFile(vector<BankAccount> &users)
{
    ifstream read("Users.txt");
    if (!read)
        return;

    string name, user, pass;
    double balance;

    while (read >> name >> balance >> user >> pass)
    {
        users.push_back(BankAccount(balance, name, user, pass));
    }
    read.close();
}

void SaveAllUsersToFile(const vector<BankAccount> &users)
{
    ofstream write("Users.txt");
    for (int i = 0; i < users.size(); i++)
    {
        write << users[i].getName() << " "
              << users[i].getBalance() << " "
              << users[i].getUserName() << " "
              << users[i].getPassword() << endl;
    }
    write.close();
}

int Login(const vector<BankAccount> &users)
{
    string user, pass;
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    for (int i = 0; i < users.size(); i++)
    {
        if (users[i].getUserName() == user && users[i].getPassword() == pass)
        {
            cout << "Login Successful!\n";
            return i;
        }
    }

    cout << "Wrong username or password!\n";
    return -1;
}

void Register(vector<BankAccount> &users)
{
    string name, user, pass;
    double balance;

    cout << "Name: ";
    cin >> name;
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;
    cout << "Balance: ";
    cin >> balance;

    users.push_back(BankAccount(balance, name, user, pass));
    SaveAllUsersToFile(users);

    cout << "Account created successfully ✅\n";
}

void ForgotPassword()
{
    ifstream read("Users.txt");
    string name, user, pass, input;
    double balance;

    cout << "Enter your username: ";
    cin >> input;

    while (read >> name >> balance >> user >> pass)
    {
        if (user == input)
        {
            cout << "Your password is: " << pass << endl;
            return;
        }
    }

    cout << "User not found!\n";
}
