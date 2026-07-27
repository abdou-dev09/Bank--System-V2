#include <iostream>
#include <vector>
#include <fstream>
#include <cctype>
#include <string>
#include <iomanip>
#include "StrLib.h"
using namespace std;

const string filename = "Clients.txt";
enum enMainMenu { eShowClientsList = 1, eAddClient = 2, eDeleteClient = 3, eUpdateClient = 4, eFindClient = 5, eTransactions = 6  , eExit = 7 };
enum enTransaction {eDeposit = 1 , eWithDraw = 2 , eSumBalances = 3 , eMainMenu = 4};
struct stClientInfo {
    string AccountNumber;
    string PINcode; 
    string FullName;
    string PhoneNumber;
    double AccountBalance;
    bool MarkToDelete = false;
    bool MarkToUpdate = false;
};
string ClientRecord(stClientInfo Client , string Delim = "#//#");
void showMainMenuScreen();
void BackToMainMenu();
void HandleMainMenuChoice(enMainMenu User_Choice, vector<stClientInfo> &vClients);
void HandleTransactionMenuChoice(enTransaction User_Choice, vector<stClientInfo> &vClients);
void PrintClientsList(vector<stClientInfo> &vClients);
void UpdateClientScreen();
void FindClientScreen();
void FindClient(vector<stClientInfo> &vClients);
void ShowEndProgram();

void PrintClientRecord(stClientInfo Client)
{
    cout << "\nThe following is the client details:\n";
    cout << "\nAccout Number: " << Client.AccountNumber;
    cout << "\nPin Code : " << Client.PINcode;
    cout << "\nName : " << Client.FullName;
    cout << "\nPhone : " << Client.PhoneNumber;
    cout << "\nAccount Balance: " << Client.AccountBalance;
}

stClientInfo ConvertRecordToData(string record){
    stClientInfo Client;
    std::vector<string> vClientData = StrLib::FillvectorsWithStringWords(record, "#//#");
    Client.AccountNumber = vClientData[0];
    Client.PINcode = vClientData[1];
    Client.FullName = vClientData[2];
    Client.PhoneNumber = vClientData[3];
    Client.AccountBalance = stod(vClientData[4]);

    return Client;
}

std::vector<stClientInfo> LoadDataFileToVector(){
    fstream MyFile;
    std::vector<stClientInfo> vClients;
    string line;
    MyFile.open(filename, std::ios::in);
    if (MyFile.is_open())
    {
        while (getline(MyFile, line))
        {
            vClients.push_back(ConvertRecordToData(line));
        }
    }
    return vClients;
}

int GetUserChoice(short from , short to){
    int choice;
    do
    {
        cout << "enter your choice [" << from << " - " << to << "]:";
        cin >> choice;
    } while (choice < from || choice > to);
    
    return choice;
}

bool IsClientFoundWithAccountNumber(string AccountNumber, std::vector<stClientInfo> &vClients, stClientInfo &Client){
    for (stClientInfo &C : vClients)
    {
        if (AccountNumber == C.AccountNumber)
        {
            Client = C;
            return true;
        }
    }
    return false;
}
void SaveCleintsTofile(vector<stClientInfo> &vClients){
    fstream MyFile;
    MyFile.open(filename, std::ios::out);
    if (MyFile.is_open())
    {
        for (stClientInfo &C : vClients)
        {
            if (C.MarkToDelete == false)
            {
                MyFile << ClientRecord(C) << endl;
            }
        }
    }
}
void GetNewClientData(vector<stClientInfo> &vClients){
    stClientInfo Client;
    char AddMore = 'y';
    do
    {
        cout << "adding New Client:" << endl;
        cout << "enter Account Number: ";
        cin >> Client.AccountNumber;
        while (IsClientFoundWithAccountNumber(Client.AccountNumber, vClients, Client))
        {
            cout << "Client With Account Number (" << Client.AccountNumber << ") Already exist. ";
            cout << "Choose Another One: ";
            cin >> Client.AccountNumber;
        }
        cout << "enter PIN code: ";
        cin >> Client.PINcode;
        cout << "enter Full Name: ";
        cin.ignore(1, '\n');
        getline(cin, Client.FullName);
        cout << "enter Phone Number: ";
        cin >> Client.PhoneNumber;
        cout << "enter Account Balance: ";
        cin >> Client.AccountBalance;
        vClients.push_back(Client);
        SaveCleintsTofile(vClients);
        cout << "Client Added SuccesFully! , Do You Want To Add Another One[Y/n]: ";
        cin >> AddMore;
    } while (tolower(AddMore) == 'y');
}

void AddClientScreen(){
    system("clear");
    cout << "--------------------------------------" << endl;
    cout << "            Add New Client            " << endl;
    cout << "--------------------------------------" << endl;
}

string GetAccountNumber(string Message){
    string AccountNumber;
    cout << Message << endl;
    cin >> AccountNumber;
    return AccountNumber;
}

bool MarkToDelete(string AccountNumber, vector<stClientInfo> &vClients){
    for (stClientInfo &C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkToDelete = true;
            return true;
        }
    }
    return false;
}

bool MarkToUpdate(string AccountNumber, vector<stClientInfo> &vClients){
    for (stClientInfo &C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            C.MarkToUpdate = true;
            return true;
        }
    }
    return false;
}

void DeleteClientScreen(){
    system("clear");
    cout << "--------------------------------------" << endl;
    cout << "          Delete New Client           " << endl;
    cout << "--------------------------------------" << endl;
}

string ClientRecord(stClientInfo ClientData, string Delim){   
    string strClientRecord = ClientData.AccountNumber + Delim + ClientData.PINcode + Delim;
    strClientRecord += ClientData.FullName + Delim + ClientData.PhoneNumber + Delim + to_string(ClientData.AccountBalance);
    return strClientRecord;
} 


void GetClientInfoToUpdate(stClientInfo &Client){
    cout << "enter PIN code: ";
    cin >> Client.PINcode;
    cout << "enter Full Name: ";
    cin.ignore(1, '\n');
    getline(cin, Client.FullName);
    cout << "enter Phone Number: ";
    cin >> Client.PhoneNumber;
    cout << "enter Account Balance: ";
    cin >> Client.AccountBalance;
}

void DeleteClient(std::vector<stClientInfo> &vClients){
    char Sure = 'n';
    stClientInfo Client;
    string AccountNumber =  GetAccountNumber("Enter Account Number To delete Client");
    if (IsClientFoundWithAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientRecord(Client);
        cout << "Are You Sure You Want To Delete This Client Account[Y/n]: ";
        cin >> Sure;
        if (tolower(Sure) == 'y')
        {
            MarkToDelete(AccountNumber, vClients);
            SaveCleintsTofile(vClients);
            vClients = LoadDataFileToVector();
            cout << "account Deleted SuccesFully!!!" << endl;
        }
    }
    else
    {
        cout << "Sorry, Account With Number (" << AccountNumber << ") Not Found" << endl;
    }
}

void UpdateClient(std::vector<stClientInfo> &vClients){
    char Sure = 'n';
    stClientInfo Client;
    string AccountNumber =  GetAccountNumber("Enter Account Number To Update Client");
    if (IsClientFoundWithAccountNumber(AccountNumber, vClients, Client))
    {
        PrintClientRecord(Client);
        cout << "Are You Sure You Want To Update This Client Infos[Y/n]: ";
        cin >> Sure;
        if (tolower(Sure) == 'y')
        {
            for (stClientInfo &C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    GetClientInfoToUpdate(C);
                    break;
                }
            }
            
            MarkToUpdate(AccountNumber, vClients);
            SaveCleintsTofile(vClients);
            vClients = LoadDataFileToVector();
            cout << "account Updated SuccesFully!!!" << endl;
        }
    }
    else
    {
        cout << "Sorry, Account With Number (" << AccountNumber << ") Not Found" << endl;
    }
}

void PrintClientData(stClientInfo Client){
    cout << " | " << setw(14) << std::left << Client.AccountNumber;
    cout << " | " << setw(15) << std::left << Client.PINcode ;
    cout << " | " << setw(30) << std::left << Client.FullName ;
    cout << " | " << setw(30) << std::left << Client.PhoneNumber;
    cout << " | " << setw(20) << std::left << Client.AccountBalance;
    cout << endl;
}

void PrintHeader(std::vector<stClientInfo> vClients){
    cout << "                                                     List Clients (" << vClients.size() << ") clients(s)                    "<< endl;
    cout << "___________________________________________________________________________________________________________________________________________________" << endl;
}
void showTransActionScreen(){
    system("clear");
    cout << "=================================================\n";
    cout << "                  Transaction Menu               \n";  
    cout << "=================================================\n";
    cout << "\n\t1) Deposit.\n";
    cout << "\t2) WithDraw.\n";
    cout << "\t3) Total Balances.\n";
    cout << "\t4) Back to Main Menu.\n";
    cout << "=================================================\n";
    enTransaction Choice = (enTransaction)GetUserChoice(1 , 4);
    std::vector<stClientInfo> vClients = LoadDataFileToVector();
    HandleTransactionMenuChoice(Choice, vClients);
}
void HandleMainMenuChoice(enMainMenu User_Choice, vector<stClientInfo> &vClients){
    switch (User_Choice)
    {
    case enMainMenu::eShowClientsList:
        PrintClientsList(vClients);
        BackToMainMenu();
        break;
    case enMainMenu::eAddClient:
        AddClientScreen();
        GetNewClientData(vClients);
        BackToMainMenu();
        break;
    case enMainMenu::eDeleteClient:
        DeleteClientScreen();
        DeleteClient(vClients);
        BackToMainMenu();
        break;
    case enMainMenu::eUpdateClient:
        UpdateClientScreen();
        UpdateClient(vClients);
        BackToMainMenu();
        break; 
    case enMainMenu::eFindClient:
        FindClientScreen();
        FindClient(vClients);
        BackToMainMenu();
        break;  
    case enMainMenu::eTransactions:
        showTransActionScreen();
        BackToMainMenu();
    case enMainMenu::eExit:
        ShowEndProgram();
        break; 
    default:
        break;
    }
}

void showMainMenuScreen(){
    system("clear");
    cout << "=================================================\n";
    cout << "               Bank System Main Menu             \n";  
    cout << "=================================================\n";
    cout << "\n\t1) Show Clients List.\n";
    cout << "\t2) Add New Client.\n";
    cout << "\t3) Delete Client.\n";
    cout << "\t4) Update Client Info.\n";
    cout << "\t5) Find Client.\n";
    cout << "\t6) Transactions.\n";
    cout << "\t7) Exit.\n";
    cout << "=================================================\n";
    enMainMenu Choice = (enMainMenu)GetUserChoice(1 , 6);
    std::vector<stClientInfo> vClients = LoadDataFileToVector();
    HandleMainMenuChoice(Choice, vClients);
}

void BackToMainMenu(){
    cout << "\nPress Any Key To Go Back To Main Menu... ";
    cin.ignore();
    cin.get();
    showMainMenuScreen();
}

void PrintClientsList(vector<stClientInfo> &vClients)
{
    system("clear");
    PrintHeader(vClients);
    for (stClientInfo &Client : vClients) 
    {
        PrintClientData(Client);
    }
}

void UpdateClientScreen() 
{
    system("clear");
    cout << "======================================\n";
    cout << "          UPDATE CLIENT INFO          \n";
    cout << "======================================\n";
}

void FindClientScreen() 
{
    system("clear");
    cout << "======================================\n";
    cout << "             FIND CLIENT              \n";
    cout << "======================================\n";
}

void FindClient(vector<stClientInfo> &vClients) 
{
    stClientInfo Client;
    string AccountNumber = GetAccountNumber("Enter Account Number To Find Client:");

    if (IsClientFoundWithAccountNumber(AccountNumber, vClients, Client)) 
    {
        PrintClientRecord(Client);
    } 
    else 
    {
        cout << "\nSorry, Account With Number (" << AccountNumber << ") Not Found.\n";
    }
}

void ShowEndProgram() 
{
    system("clear");
    cout << "=================================================\n";
    cout << "         PROGRAM TERMINATED SUCCESSFULLY         \n";
    cout << "=================================================\n";
}
void DepositScreen(){
    system("clear");
    cout << "--------------------------------------" << endl;
    cout << "            Deposit Screen            " << endl;
    cout << "--------------------------------------" << endl;
}
void Deposit(vector<stClientInfo> &vClients){
    char Sure = 'y';
    stClientInfo Client;
    string AccountNumber = GetAccountNumber("Enter Account Number:");
    double DepositAmount;
    if (IsClientFoundWithAccountNumber(AccountNumber , vClients , Client))
    {
        PrintClientRecord(Client);
        cout << "Enter Deposit Amount: " << endl;
        cin >> DepositAmount;
        cout << "Are you Sure You Want To Perform This Transaction[Y/n]: ";
        cin >> Sure;
        if (tolower(Sure) == 'y')
        {
            for (stClientInfo &C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    C.AccountBalance += DepositAmount;
                    SaveCleintsTofile(vClients);
                    cout << "Done SuccesFully!!! , New Balance is: " << C.AccountBalance << endl;
                    break;
                }
                
            }
            
        }
        
    }
    else
    {
        cout << "Account With Number (" << AccountNumber << ") Not Found!!!" << endl;
    }

}
void WithDrawScreen(){
    system("clear");
    cout << "--------------------------------------" << endl;
    cout << "           WithDraw Screen            " << endl;
    cout << "--------------------------------------" << endl;
}
void WithDraw(vector<stClientInfo> &vClients){
    char Sure = 'y';
    stClientInfo Client;
    string AccountNumber = GetAccountNumber("Enter Account Number:");
    double WithDrawAmount;
    if (IsClientFoundWithAccountNumber(AccountNumber , vClients , Client))
    {
        PrintClientRecord(Client);
        cout << "Enter WithDraw Amount: " << endl;
        cin >> WithDrawAmount;
        cout << "Are you Sure You Want To Perform This Transaction[Y/n]: ";
        cin >> Sure;
        if (tolower(Sure) == 'y')
        {
            for (stClientInfo &C : vClients)
            {
                if (C.AccountNumber == AccountNumber)
                {
                    while (C.AccountBalance < WithDrawAmount)
                    {
                        cout << "With Draw Ammount Must Be Less Than " << C.AccountBalance << endl;
                        cout << "enter another Amount: " ;
                        cin >> WithDrawAmount;
                    }
                        C.AccountBalance -= WithDrawAmount;
                        SaveCleintsTofile(vClients);
                        cout << "Done SuccesFully!!! , New Balance is: " << C.AccountBalance << endl;
                        break;
                    
                    
                }
                
                
                
                
            }
            
        }
        
    }
    else
    {
        cout << "Account With Number (" << AccountNumber << ") Not Found!!!" << endl;
    }

}
void PrintBalanceClientData(stClientInfo Client){
    cout << " | " << setw(14) << std::left << Client.AccountNumber;
    cout << " | " << setw(30) << std::left << Client.FullName ;
    cout << " | " << setw(20) << std::left << Client.AccountBalance;
    cout << endl;
}
void SimpleBalanceList(vector<stClientInfo> &vClients){
    double sum = 0;
    cout << "         List Clients (" << vClients.size() << ") clients(s)                    "<< endl;
    cout << "_______________________________________________________________" << endl;
    for (stClientInfo &C : vClients)
    {
        PrintBalanceClientData(C);
        sum += C.AccountBalance;
    }
    cout << "\n\t\t\t\t Sum Of Balances Is: " << sum << endl;

}
void HandleTransactionMenuChoice(enTransaction User_Choice , vector<stClientInfo> &vClients){
    switch (User_Choice)
    {
    case enTransaction::eDeposit:
        DepositScreen();
        Deposit(vClients);
        BackToMainMenu();
        break;
    case enTransaction::eWithDraw:
        WithDrawScreen();
        WithDraw(vClients);
        BackToMainMenu();
        break;
    case enTransaction::eSumBalances:
        SimpleBalanceList(vClients);
        BackToMainMenu();
        break;
    case enTransaction::eMainMenu:
        showMainMenuScreen();
        break;
    default:
        break;
    }
}

int main() 
{
    showMainMenuScreen();
    return 0;
}
