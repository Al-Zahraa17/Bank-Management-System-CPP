
#include <string>
#include <iostream>
#include <iomanip>
#include <vector>
#include <fstream>

using namespace std;
const string ClientsFileName = "Client.txt";
void MainMenuScreen();
void ShowInScreen();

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
    exitOption = 6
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

sClient ConvertLinetoRecord(string Line, string Seperator = "#//#")
{
    sClient Client;
    vector<string> vClientData = SplitString(Line, Seperator);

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

vector <sClient> LoadCleintsDataFromFile(string FileName)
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
    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    PrintAllClientsData(vClients);
}


void GoBackToMainMenu()
{
    cout << "\n\nPress Enter to go back to Main Menu...";
    system("pause>0");
    ShowInScreen();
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

string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
    string stClientRecord = "";

    stClientRecord += Client.AccountNumber + Seperator;
    stClientRecord += Client.PinCode + Seperator;
    stClientRecord += Client.Name + Seperator;
    stClientRecord += Client.Phone + Seperator;
    stClientRecord += to_string(Client.AccountBalance);

    return stClientRecord;
}

void AddNewClients()
{
    sClient TempClient;
    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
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

void AddNewClientsScreen()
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

vector <sClient> SaveCleintsDataToFile(string FileName, vector <sClient> vClients)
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
            SaveCleintsDataToFile(ClientsFileName, vClients);

            // Refresh Clients
            vClients = LoadCleintsDataFromFile(ClientsFileName);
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

void DeleteClientScreen()
{
    cout << "-------------------------------------------------" << endl;
    cout << "\t\tDelete Client Screen" << endl;
    cout << "-------------------------------------------------" << endl;

    vector <sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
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
            SaveCleintsDataToFile(ClientsFileName, vClients);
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

void UpdateClientInfoScreen()
{
    cout << "-------------------------------------------------" << endl;
    cout << "\t\tUpdate Client Info Screen" << endl;
    cout << "-------------------------------------------------" << endl;

    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
    string AccountNumber = ReadClientAccountNumber();
    UpdateClientByAccountNumber(AccountNumber, vClients);
}

void FindClientScreen()
{
    sClient Client;
    string AccountNumber;
    cout << "-------------------------------------------------" << endl;
    cout << "\t\t\tFind Client Screen" << endl;
    cout << "-------------------------------------------------" << endl;

    vector<sClient> vClients = LoadCleintsDataFromFile(ClientsFileName);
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

void ShowEndScreen()
{
    cout << "-------------------------------------------------" << endl;
    cout << "\t\tProgram Ends :-)" << endl;
    cout << "-------------------------------------------------" << endl;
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
        AddNewClientsScreen();
        GoBackToMainMenu();
        break;

    case enMainMenuOptions::deleteClient:
        system("cls");
        DeleteClientScreen();
        GoBackToMainMenu();
        break;

    case enMainMenuOptions::updateClientInfo:
        system("cls");
        UpdateClientInfoScreen();
        GoBackToMainMenu();
        break;

    case enMainMenuOptions::findClient:
        system("cls");
        FindClientScreen();
        GoBackToMainMenu();
        break;

    case enMainMenuOptions::exitOption:
        system("cls");
        ShowEndScreen();
        break;
    }
}

void MainMenuScreen()
{
    system("cls");
    cout << "=================================================" << endl;
    cout << "                Main Menu Screen                 " << endl;
    cout << "=================================================" << endl;
    cout << "\t\t[1] Show Client List.             " << endl;
    cout << "\t\t[2] Add New Client.               " << endl;
    cout << "\t\t[3] Delete Client.                " << endl;
    cout << "\t\t[4] Update Client Info.           " << endl;
    cout << "\t\t[5] Find Client.                  " << endl;
    cout << "\t\t[6] Exit.                         " << endl;
    cout << "=================================================" << endl;
}

void ShowInScreen()
{
    short op;
    MainMenuScreen();
    cout << "Choose what do you want to do? [1 to 6]? ";
    cin >> op;
    OrganizeOptions((enMainMenuOptions)op);
}

int main()
{
    ShowInScreen();
    return 0;
}
