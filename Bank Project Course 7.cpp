#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
using namespace std;
const string MyfileName = "Client.txt";
struct sClient
{
    string AccountNumber;
    string Pincode;
    string Name;
    string Phone;
    double AccountBalance;
};
// ================= Split String =================
vector<string> SplitString(string str, string Delim)
{
    vector<string> vstring;
    string word;
    int pos;
    while ((pos = str.find(Delim)) != string::npos)
    {
        word = str.substr(0, pos);
        if (!word.empty())
            vstring.push_back(word);
        str.erase(0, pos + Delim.length());
    }
    if (!str.empty())
        vstring.push_back(str);
    return vstring;
}
// ================= Convert Line To Record =================
sClient ConvertLineToRecord(string line, string Sepertor = "#//#")
{
    sClient Client;
    vector<string> vstring = SplitString(line, Sepertor);
    if (vstring.size() >= 5) {
        Client.AccountNumber = vstring[0];
        Client.Pincode = vstring[1];
        Client.Name = vstring[2];
        Client.Phone = vstring[3];
        Client.AccountBalance = stod(vstring[4]);
    }
    return Client;
}
// ================= Load Clients From File =================
vector<sClient> LoadClientDataFromFile(string FileName)
{
    vector<sClient> vClient;
    fstream myfile(FileName, ios::in);
    if (myfile.is_open())
    {
        string line;
        while (getline(myfile, line))
        {
            vClient.push_back(ConvertLineToRecord(line));
        }
        myfile.close();
    }
    return vClient;
}
// ================= Print One Client =================
void PrintClientRecord(sClient Client)
{
    cout << "| " << left << setw(15) << Client.AccountNumber;
    cout << "| " << left << setw(10) << Client.Pincode;
    cout << "| " << left << setw(40) << Client.Name;
    cout << "| " << left << setw(12) << Client.Phone;
    cout << "| " << left << setw(15) << Client.AccountBalance;
}
// ================= Print All Clients =================
void PrintAllClientData(vector<sClient> vClient)
{
    cout << "\t\t\t\tClient List (" << vClient.size() << ") Client(s).\n";
    cout << "-----------------------------------------------------------------------------------------------\n";
    cout << "| " << left << setw(15) << "AccountNumber";
    cout << "| " << left << setw(10) << "Pincode";
    cout << "| " << left << setw(40) << "Name";
    cout << "| " << left << setw(12) << "Phone";
    cout << "| " << left << setw(15) << "AccountBalance";
    cout << "\n-----------------------------------------------------------------------------------------------\n";
    for (const sClient& Client : vClient)
    {
        PrintClientRecord(Client);
        cout << endl;
    }
    cout << "-----------------------------------------------------------------------------------------------\n";
}
void readdatatofile(string filename, string data)
{
    fstream myfile;
    myfile.open(filename, ios::out | ios::app);
    {
        if (myfile.is_open())
        {
            myfile << data << endl;
            myfile.close();
        }
    }
}
sClient ReadNewClient()
{
    sClient Client;
    cout << "Enter Account Number? ";
    //Usage of std::ws will extract all the whitespace character
    getline(cin >> ws, Client.AccountNumber);
    cout << "Enter PinCode? ";
    getline(cin, Client.Pincode);
    cout << "Enter Name? ";
    getline(cin, Client.Name);
    cout << "Enter Phone? ";
    getline(cin, Client.Phone);
    cout << "Enter AccountBalance? ";
    cin >> Client.AccountBalance;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return Client;
}
string ConvertRecordToLine(sClient Client, string Seperator = "#//#")
{
    string stClintRecord = "";
    stClintRecord += Client.AccountNumber + Seperator;
    stClintRecord += Client.Pincode + Seperator;
    stClintRecord += Client.Name + Seperator;
    stClintRecord += Client.Phone + Seperator;
    stClintRecord += to_string(Client.AccountBalance);
    return stClintRecord;
}
void SaveClientsToFile(string FileName, vector<sClient>& vClients)
{
    fstream MyFile(FileName, ios::out);
    for (sClient& C : vClients)
    {
        MyFile << ConvertRecordToLine(C) << endl;
    }
    MyFile.close();
}
bool FindClientByAccountNumber(string AccountNumber,vector<sClient>& vClients, sClient& Client)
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

void AddNewClient(vector<sClient>& vClient)
{
    cout << "--------------------------------------------" << endl;
    cout << "\t\t\tAdd New Clients Screen" << endl;
    cout << "--------------------------------------------" << endl;
    cout << "Adding New Client:\n" << endl;
    string AccountNumber;
    sClient tempClient;
    cout << "Enter Account Number? ";
    getline(cin >> ws, AccountNumber);
    while (FindClientByAccountNumber(AccountNumber, vClient, tempClient)) {

         
        cout << "Client With ["<<AccountNumber<<"] already Exists , Enter Another Account Number ";
        getline(cin >> ws, AccountNumber);
    }
    sClient Client = ReadNewClient();
    vClient.push_back(Client);
    SaveClientsToFile(MyfileName, vClient);
}
bool DeleteClientByAccountNumber(string AccountNumber, vector<sClient>&vClients, sClient& Client)
{
    for (auto it = vClients.begin(); it != vClients.end(); it++)
    {
        if (it->AccountNumber == AccountNumber)
        {
            Client = *it;
            vClients.erase(it);
            return true;
        }
    }
    return false;
}
string ReadAccountNumber()
{
    string AccountNumber;
    cout << "Please Enter Account Number: ";
    getline(cin >> ws, AccountNumber);
    return AccountNumber;
}
void PrintClientDetails(sClient& Client)
{
    cout << "\nThe Following are the Client Details:\n";
    cout << "---------------------------------------------" << endl;
    cout << "\nAccount Number : " << Client.AccountNumber << endl;
    cout << "Pin Code       :  " << Client.Pincode << endl;
    cout << "Name           :   " << Client.Name << endl;
    cout << "Phone          : " << Client.Phone << endl;
    cout << "AccountBalance : " << Client.AccountBalance << endl;
    cout << "---------------------------------------------" << endl;
        
}
void DeleteClient(vector<sClient>& vClient)
{
    cout << "---------------------------------------------" << endl;
    cout << "\t\tDelete Client Screen" << endl;
    cout << "---------------------------------------------" << endl;
    string AccountNumber = ReadAccountNumber();
    sClient Client;

    bool found = FindClientByAccountNumber(AccountNumber, vClient, Client);
    if (!found)
    {
        cout << "\nClient not found!\n";
        return;
    }

     
    PrintClientDetails(Client);

    char ch;
    cout << "\nAre you sure you want to delete this client? Y/N: ";
    cin >> ch;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (toupper(ch) == 'Y')
    {
        if (DeleteClientByAccountNumber(AccountNumber, vClient, Client))
        {
            SaveClientsToFile(MyfileName, vClient);
        }
        cout << "\nClient Deleted Successfully.\n";
    }
}
bool UpdateClientByAccountNumber(string AccountNumber, vector<sClient>&vClients, sClient& Client)
{
    for (auto& C : vClients)
    {
        if (C.AccountNumber == AccountNumber)
        {
            Client = C; //  save old Data
            cout << "\nEnter New Client Data:\n";
            sClient NewClient = ReadNewClient();
            // save Account Number
            NewClient.AccountNumber = AccountNumber;
            C = NewClient; //  vector for Update
            return true;
        }
    }
    return false;
}
void UpdateClient(vector<sClient>& vClient)
{
    cout << "---------------------------------------------" << endl;
    cout << "\t\tUpdate Client Screen" << endl;
    cout << "---------------------------------------------" << endl;
    string AccountNumber = ReadAccountNumber();
    sClient Client;

    bool found = FindClientByAccountNumber(AccountNumber, vClient, Client);
    if (!found)
    {
        cout << "\nClient not found!\n";
        return;
    }


    PrintClientDetails(Client);

    char ch;
    cout << "\nAre you sure you want to Update this client? Y/N: ";
    cin >> ch;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (toupper(ch) == 'Y')
    {
        if (UpdateClientByAccountNumber(AccountNumber, vClient, Client))
        {
            SaveClientsToFile(MyfileName, vClient);
        }
        cout << "\nClient Update Successfully.\n";
    }
}
void FindClient(vector<sClient>& vClient)
{
    cout << "---------------------------------------------" << endl;
    cout << "\t\tFind Client Screen" << endl;
    cout << "---------------------------------------------" << endl;
    string AccountNumber = ReadAccountNumber();
    sClient Client;

    bool found = FindClientByAccountNumber(AccountNumber, vClient, Client);
    if (found)
    {
        PrintClientDetails(Client);
    }
    else
    {
        cout << "\n\nClient with Account Number["<<AccountNumber << "] is Not Found!\n" << endl;
    }

}

// ================= Print Main Menue Screen =================
int ReadNumber()
{
    int Number;
    cin >> Number;
    return Number;
}

int PrientMainMenueScreen()
{
    cout << "===================================================="<<endl;
    cout << "\t\t\tMain Menue Screen" << endl;
    cout << "====================================================" << endl;
    cout << "\t\t[1] Show Client List.11111" << endl;
    cout << "\t\t[2] Add New Client." << endl;
    cout << "\t\t[3] Delete Client." << endl;
    cout << "\t\t[4] Update Client Info." << endl;
    cout << "\t\t[5] find Client." << endl;
    cout << "\t\t[6] Exit." << endl;
    cout << "====================================================" << endl;
    cout << "Choose What Do You Want To Do ? [1 to 6]? ";
     
    return ReadNumber();
}
// ================= Main =================
int main()
{
    vector<sClient> vClient = LoadClientDataFromFile(MyfileName);
    int Number = PrientMainMenueScreen();

    while (Number != 6) 
    {
        switch (Number)
        {
        case 1:
            system("cls");
            PrintAllClientData(vClient);
            system("pause");
            system("cls");
            break;

        case 2:
            system("cls");
            AddNewClient(vClient);
            system("pause");
            system("cls");
            break;
        case 3:
            system("cls");
            DeleteClient(vClient);
            system("pause");
            system("cls");
            break;
        case 4:
            system("cls");
            UpdateClient(vClient);
            system("pause");
            system("cls");
            break;
        case 5:
            system("cls");
            FindClient(vClient);
            system("pause");
            system("cls");
            break;
        default:
            cout << "Invalid choice, try again.\n";
            system("pause");
            system("cls");
            break;
        }
        Number = PrientMainMenueScreen();
    }
}
