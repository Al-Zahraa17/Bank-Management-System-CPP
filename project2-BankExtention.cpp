
#include <string>
#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>

using namespace std;
const string ClientsFileName = "Client.txt";
void MainMenuScreen();
void ShowTransactionsMenuScreen();

struct sClient
{
    string AccountNumber;
    string PinCode;
    string Name;
    string Phone;
    double AccountBalance = 0;
    bool MarkForDelete = false;
};

enum enMainMenuOptions {
    showClientList = 1,
    addNewClient = 2,
    deleteClient = 3,
    updateClientInfo = 4,
    findClient = 5,
    Transaction = 6,
    exitOption = 7
};

enum enTransactionsMenuOptions{
    eDeposit = 1,
    eWithdraw = 2,
    eTotalBalances = 3,
    eShowMainMenu = 4
};

vector<string> SplitString(string S1, string Delim)
{
    vector<string> vString;
    short pos = 0;
    string sWord; // define a string variable
    // use find() function to get the position of the delimiters
    while ((pos = S1.find(Delim)) != std::string::npos)
    {
        sWord = S1.substr(0, pos); // store the word
        if (sWord != "")
        {
            vString.push_back(sWord);
        }
        S1.erase(0, pos + Delim.length()); /* erase() until
        position and move to next word. */
    }

    if (S1 != "")
    {
        vString.push_back(S1); // it adds last word of the string.
    }
    return vString;
}

sClient ConvertLinetoRecord(string Line, string Separator = "#//#")
{
    sClient Client;
    vector<string> vClientData = SplitString(Line, Separator);

    if (vClientData.size() >= 5)
    {
        Client.AccountNumber = vClientData[0];
        Client.PinCode = vClientData[1];
        Client.Name = vClientData[2];
        Client.Phone = vClientData[3];
        Client.AccountBalance = stod(vClientData[4]); // cast string to double
    }
    return Client;
}

vector <sClient> LoadClientsDataFromFile(string FileName)
{
    vector <sClient> vClients;
    fstream MyFile;

    MyFile.open(FileName, ios::in); // read Mode
    if (MyFile.is_open())
    {
        string Line;
        sClient Client;
        while (getline(MyFile, Line))
        {
            if (Line != "")
            {
                Client = ConvertLinetoRecord(Line);
                vClients.push_back(Client); // means one member of this vector is that line (if there are 3 lines in file then there are 3 elements in vector)
            }
        }
        MyFile.close();
    }
    return vClients;
}

void PrintClientRecord(sClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(10) << left << Client.PinCode;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.Phone;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintAllClientsData(vector <sClient> vClients)
{
    //Header
    cout << "\n\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
    cout <<
    "\n_____________________________________________________________________________________";
    cout << "_________\n" << endl;
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(10) << "Pin Code";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(12) << "Balance";
    cout <<
    "\n_____________________________________________________________________________________";
    cout << "_________\n" << endl;

    //All clients
    for (sClient& Client : vClients)
    {
        PrintClientRecord(Client);
        cout << endl;
    }
    cout <<
    "\n_____________________________________________________________________________________";
    cout << "_________\n" << endl;
}

void ShowClientList()
{
    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    PrintAllClientsData(vClients);
}

void GoBackToTransactionsMenu()
{
    cout << "\n\nPress Enter to go back to Transaction Menu...";
    system("pause>0");
    ShowTransactionsMenuScreen();
}

void GoBackToMainMenu()
{
    cout << "\n\nPress Enter to go back to Main Menu...";
    system("pause>0");
    MainMenuScreen();
}

sClient ReadNewClient(string AccountNumber)
{
    sClient Client;
    Client.AccountNumber = AccountNumber;

    cout << "Enter PinCode? ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;
}

void AddDataLineToFile(string fileName, string stDataLine)
{
    fstream MyFile;
    MyFile.open(fileName, ios::out | ios::app);

    if (MyFile.is_open())
    {
        MyFile << stDataLine << endl;
        MyFile.close();
    }
}

bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client)
{
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}

string ReadClientAccountNumber()
{
    string AccountNumber = "";
    cout << "\nPlease enter AccountNumber? ";
    cin >> AccountNumber;

    return AccountNumber;
}

string ConvertRecordToLine(sClient Client, string Separator = "#//#")
{
    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Separator;
    stClientRecord += Client.PinCode + Separator;
    stClientRecord += Client.Name + Separator;
    stClientRecord += Client.Phone + Separator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;
}

void AddNewClients()
{
    sClient TempClient;
    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    char AddMore = 'n';

    do
    {
        cout << "\nAdding New Client:\n";
        string AccountNumber;
        cout << "Enter Account Number? ";
        cin >> AccountNumber;

        while (FindClientByAccountNumber(AccountNumber, vClients, TempClient))
        {
            cout << "\nClient with [" << AccountNumber << "] already exists, Enter another Account Number? ";
            cin >> AccountNumber;
        }

        sClient NewClient = ReadNewClient(AccountNumber);
        AddDataLineToFile(ClientsFileName, ConvertRecordToLine(NewClient));
        vClients.push_back(NewClient);

        cout << "\nClient Added Successfully, do you want to add more clients? (y/n)? ";
        cin >> AddMore;

    } while (AddMore == 'y' || AddMore == 'Y');
}

void ShowAddNewClientsScreen()
{
    cout << "-------------------------------------------------" << endl;
    cout << "\t\tAdd New Clients Screen" << endl;
    cout << "-------------------------------------------------" << endl;
    AddNewClients();
}

bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkForDelete = true;
            return true;
        }
    }
    return false;
}

vector <sClient> SaveClientsDataToFile(string FileName, vector <sClient> vClients)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out); // overwrite
    string DataLine;
    if (MyFile.is_open())
    {
        for (sClient& C : vClients)
        {
            if (C.MarkForDelete == false)
            {
                // we only write records that are not marked for delete.
                DataLine = ConvertRecordToLine(C);
                MyFile << DataLine << endl;
            }
        }
        MyFile.close();
    }
    return vClients;
}

void PrintClientCard(sClient Client)
{
    cout << "\nThe following are the client details:\n";
    cout << "\nAccount Number : " << Client.AccountNumber;
    cout << "\nPin Code       : " << Client.PinCode;
    cout << "\nName           : " << Client.Name;
    cout << "\nPhone          : " << Client.Phone;
    cout << "\nAccount Balance: " << Client.AccountBalance;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want to delete this client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            MarkClientForDeleteByAccountNumber(AccountNumber, vClients);
            SaveClientsDataToFile(ClientsFileName, vClients);

            // Refresh Clients
            vClients = LoadClientsDataFromFile(ClientsFileName);
            cout << "\n\nClient Deleted Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
    }
    return false;
}

void ShowDeleteClientScreen()
{
    cout << "-------------------------------------------------" << endl;
    cout << "\t\tDelete Client Screen" << endl;
    cout << "-------------------------------------------------" << endl;

    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    DeleteClientByAccountNumber(AccountNumber, vClients);
}

sClient ChangeClientRecord(string AccountNumber)
{
    sClient Client;
    Client.AccountNumber = AccountNumber;

    cout << "\n\nEnter PinCode? ";
    getline(cin >> ws, Client.PinCode);

    cout << "Enter Name? ";
    getline(cin, Client.Name);

    cout << "Enter Phone? ";
    getline(cin, Client.Phone);

    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;

    return Client;
}

bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>& vClients)
{
    sClient Client;
    char Answer = 'n';
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);
        cout << "\n\nAre you sure you want to update this client? y/n? ";
        cin >> Answer;
        if (Answer == 'y' || Answer == 'Y')
        {
            for (sClient& C : vClients) // & is important because we want to update the record in the vector not a copy of it
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C = ChangeClientRecord(AccountNumber);
                    break;
                }
            }
            SaveClientsDataToFile(ClientsFileName, vClients);
            cout << "\n\nClient Updated Successfully.";
            return true;
        }
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
    }
    return false;
}

void ShowUpdateClientScreen()
{
    cout << "-------------------------------------------------" << endl;
    cout << "\t\tUpdate Client Info Screen" << endl;
    cout << "-------------------------------------------------" << endl;

    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowFindClientScreen()
{
    sClient Client;
    string AccountNumber;
    cout << "-------------------------------------------------" << endl;
    cout << "\t\t\tFind Client Screen" << endl;
    cout << "-------------------------------------------------" << endl;

    vector<sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    AccountNumber = ReadClientAccountNumber();
    if (FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientCard(Client);
    }
    else
    {
        cout << "\nClient with Account Number (" << AccountNumber << ") is Not Found!";
    }
}

bool DepositBalanceToClient(string AccountNumber, vector <sClient> vClients, double DepositAmount)
{
    vClients = LoadClientsDataFromFile(ClientsFileName);
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.AccountBalance += DepositAmount;
            SaveClientsDataToFile(ClientsFileName, vClients);
            cout<<"\n\nDone Successfully. New balance is: "<<C.AccountBalance;
            return true;
        }
    }
    return false;
}

void ShowDepositScreen()
{
    cout << "-------------------------------------------------" << endl;
    cout << "\t\t Deposit Screen" << endl;
    cout << "-------------------------------------------------" << endl;

    double DepositAmount;
    sClient Client;
    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    char DepositConfirmation = 'n';
    string AccountNumber = ReadClientAccountNumber();
    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exist.";
        AccountNumber= ReadClientAccountNumber();
    }
    PrintClientCard(Client);
    cout<<"\nPlease enter deposit amount? ";
    cin>>DepositAmount;

    cout << "\nAre you sure you want perform this transaction? (y/n)? ";
    cin >> DepositConfirmation;
    if(DepositConfirmation == 'y' || DepositConfirmation == 'Y')
    {
        DepositBalanceToClient(AccountNumber, vClients, DepositAmount);
    }
}
bool WithdrawBalanceFromClient(string AccountNumber, vector <sClient> vClients, double WithdrawAmount)
{
    vClients = LoadClientsDataFromFile(ClientsFileName);
    for (sClient& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.AccountBalance -= WithdrawAmount;
            cout<<"\n\nDone Successfully. New balance is: "<<C.AccountBalance;
            SaveClientsDataToFile(ClientsFileName, vClients);
            return true;
        }
    }
    return false;
}

void ShowWithdrawScreen()
{
    cout << "-------------------------------------------------" << endl;
    cout << "\t\t Withdraw Screen" << endl;
    cout << "-------------------------------------------------" << endl;

    double WithdrawAmount=0;
    sClient Client;
    
    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    char WithdrawConfirmation = 'n';
    string AccountNumber = ReadClientAccountNumber();
    while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
    {
        cout << "\nClient with [" << AccountNumber << "] does not exist.";
        AccountNumber = ReadClientAccountNumber();
    }
    PrintClientCard(Client);
    cout<<"\nPlease enter withdraw amount? ";
    cin>>WithdrawAmount;
    while(WithdrawAmount > Client.AccountBalance)
    {
        cout<<"Amount Exceeds the balance, you can withdraw up to : "<<Client.AccountBalance;
        cout<<"\nPlease enter another amount? ";
        cin>>WithdrawAmount;
    }
    cout << "\nAre you sure you want perform this transaction? (y/n)? ";
    cin >> WithdrawConfirmation;
    if(WithdrawConfirmation == 'y' || WithdrawConfirmation == 'Y')
    {
        WithdrawBalanceFromClient(AccountNumber, vClients, WithdrawAmount);
    }
}
double TotalBalances(vector <sClient> vClients)
{
    double sum=0;
    for (sClient& Client : vClients)
    {
        sum += Client.AccountBalance;
    }
    return sum;
}
void PrintClientBalanceRecord(sClient Client)
{
    cout << "| " << setw(15) << left << Client.AccountNumber;
    cout << "| " << setw(40) << left << Client.Name;
    cout << "| " << setw(12) << left << Client.AccountBalance;
}
void PrintBalancesList(vector <sClient> vClients)
{
    //Header
    cout << "\n\t\t\t\tBalances List (" << vClients.size() << ") Client(s).";
    cout <<
    "\n_____________________________________________________________________________________\n";
    cout << "| " << left << setw(15) << "Account Number";
    cout << "| " << left << setw(40) << "Client Name";
    cout << "| " << left << setw(12) << "Balance";
    cout <<
    "\n_____________________________________________________________________________________\n";

    //All clients
    for (sClient& Client : vClients)
    {
        PrintClientBalanceRecord(Client);
        cout << endl;
    }
    cout <<
    "\n_____________________________________________________________________________________\n";
}
void ShowTotalBalancesScreen()
{
    vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
    PrintBalancesList(vClients);
    cout<<"\t\t\t\t\t    Total Balances = " <<TotalBalances(vClients)<<endl;
}

void OrganizeTransactionsOptions(enTransactionsMenuOptions enOptions){
    switch(enOptions)
    {
    case enTransactionsMenuOptions::eDeposit:
        system("cls");
        ShowDepositScreen();
        GoBackToTransactionsMenu();
        break;
        
    case enTransactionsMenuOptions::eWithdraw:
        system("cls");
        ShowWithdrawScreen();
        GoBackToTransactionsMenu();
        break;
        
    case enTransactionsMenuOptions::eTotalBalances:
        system("cls");
        ShowTotalBalancesScreen();
        GoBackToTransactionsMenu();
        break;
        
    case enTransactionsMenuOptions::eShowMainMenu:
        MainMenuScreen();
    }
}

void ShowEndScreen()
{
    cout << "-------------------------------------------------" << endl;
    cout << "\t\tProgram Ends :-)" << endl;
    cout << "-------------------------------------------------" << endl;
}

short ReadOption()
{
    cout << "Choose what do you want to do? [1 to 4]? ";
    short Choice = 0;
    cin >> Choice;
    return Choice;
}

void OrganizeOptions(enMainMenuOptions enOptions)
{
    switch (enOptions)
    {
    case enMainMenuOptions::showClientList:
        system("cls");
        ShowClientList();
        GoBackToMainMenu();
        break;

    case enMainMenuOptions::addNewClient:
        system("cls");
        ShowAddNewClientsScreen();
        GoBackToMainMenu();
        break;

    case enMainMenuOptions::deleteClient:
        system("cls");
        ShowDeleteClientScreen();
        GoBackToMainMenu();
        break;

    case enMainMenuOptions::updateClientInfo:
        system("cls");
        ShowUpdateClientScreen();
        GoBackToMainMenu();
        break;

    case enMainMenuOptions::findClient:
        system("cls");
        ShowFindClientScreen();
        GoBackToMainMenu();
        break;

    case enMainMenuOptions::Transaction:
        system("cls");
        ShowTransactionsMenuScreen();
        break;

    case enMainMenuOptions::exitOption:
        system("cls");
        ShowEndScreen();
        break;
    }
}

void ShowTransactionsMenuScreen()
{
    system("cls");
    cout << "=================================================" << endl;
    cout << "            Transactions Menu Screen             " << endl;
    cout << "=================================================" << endl;
    cout << "\t\t[1] Deposit.               " << endl;
    cout << "\t\t[2] Withdraw.               " << endl;
    cout << "\t\t[3] Total Balances.        " << endl;
    cout << "\t\t[4] Main Menu.             " << endl;
    cout << "=================================================" << endl;
    OrganizeTransactionsOptions((enTransactionsMenuOptions)ReadOption());
}
void MainMenuScreen()
{
    system("cls");
    short op;
    cout << "=================================================" << endl;
    cout << "                Main Menu Screen                 " << endl;
    cout << "=================================================" << endl;
    cout << "\t\t[1] Show Client List.             " << endl;
    cout << "\t\t[2] Add New Client.               " << endl;
    cout << "\t\t[3] Delete Client.                " << endl;
    cout << "\t\t[4] Update Client Info.           " << endl;
    cout << "\t\t[5] Find Client.                  " << endl;
    cout << "\t\t[6] Transactions.                 " << endl;
    cout << "\t\t[7] Exit.                         " << endl;
    cout << "=================================================" << endl;
    cout << "Choose what do you want to do? [1 to 7]? ";
    cin >> op;
    OrganizeOptions((enMainMenuOptions)op);
}

int main()
{
    MainMenuScreen();

    return 0;
}
