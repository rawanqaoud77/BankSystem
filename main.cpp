#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
using namespace std;
const string ClientFileName="Clients1.txt";
const string UsersFileName="Users.txt";
struct stClientData{
string AccountNumber,PinCode,Name,Phone;
float AccountBalance;
bool MakeForDelete=false;
};
struct stUserData{
string UserName,Password="";
short Permission=0;
bool MakeForDelete=false;
};
enum enUserPermission{
ePAll = -1,
ePListClients = 1,
ePAddClients = 2,
ePDeleteClients = 4,
epUpdateClients = 8,
ePFindClients = 16,
ePTransActions = 32,
ePManageUsers = 64
};
stUserData CurrentUser;

vector<string> SplitString(string str,string Separator){
vector<string> vWords;
string sWord=""; 
short pos=0;
while((pos=str.find(Separator))!=std::string::npos){
sWord=str.substr(0,pos);
if(sWord!="")
vWords.push_back(sWord);
str.erase(0,pos+Separator.length());
}
if(str!="")
vWords.push_back(str);
return vWords;
}
stClientData ConvertDataLineToRecords(string line,string Separator="#//#"){
    stClientData client;
    vector<string> vRecords=SplitString(line,Separator);
    client.AccountNumber=vRecords[0];
    client.PinCode=vRecords[1];
    client.Name=vRecords[2];
    client.Phone=vRecords[3];
    client.AccountBalance=stod(vRecords[4]);
    return client;
}
string ConvertRecordsToDataLine(stClientData client,string Separator="#//#"){
    string line;
    line+=client.AccountNumber+Separator;
    line+=client.PinCode+Separator;
    line+=client.Name+Separator;
    line+=client.Phone+Separator;
    line+=to_string(client.AccountBalance);
    return line;
}
vector<stClientData> LoadClientsDataFromFile(string FileName){
vector<stClientData> vClients;
fstream ClientsFile;
string line;
stClientData client;
ClientsFile.open(FileName,ios::in);
if(ClientsFile.is_open()){
    while(getline(ClientsFile,line)){
    client=ConvertDataLineToRecords(line);
    vClients.push_back(client);
    }
ClientsFile.close();
}
return vClients;
}
vector<stClientData> SaveClientsDataToFile(string FileName,vector<stClientData> vClients){
fstream ClientsFile;
string line;
ClientsFile.open(FileName,ios::out);
if(ClientsFile.is_open()){
    for(stClientData &client:vClients){
        if(client.MakeForDelete==false){
        line=ConvertRecordsToDataLine(client);
        ClientsFile<<line<<endl;
        }}
ClientsFile.close();
}
return vClients;
}
void PrintClientCard(stClientData client){
    cout<<"\n\n---------------------------------------------\n";
    cout<<"\nAccount Number  :"<<client.AccountNumber;
    cout<<"\nPin code        :"<<client.PinCode;
    cout<<"\nName            :"<<client.Name;
    cout<<"\nPhone           :"<<client.Phone;
    cout<<"\nAccount Balance :"<<client.AccountBalance;
    cout<<"\n---------------------------------------------\n\n";
}

bool FindClientByAccountNumber(string AccountNumber,vector<stClientData> vClients,stClientData &client){
if(vClients.size()>0){
for(stClientData c:vClients){
    if(AccountNumber==c.AccountNumber){
        client=c;
        return true;
    }
}}
return false;
}
void  ShowManageUsersScreen();
void ShowTransactionScreen();
void ShowMainScreen();
void GoBackMainScreen() {
#ifdef _WIN32
  system("pause");
#else

  cout << "Press any key to go back to transactions menu...\n";

  cin.ignore();
  cin.get();
#endif
  system("cls");
  ShowMainScreen();
}
void ShowAccesDenied();
void GoManageUsersScreen() {
#ifdef _WIN32
  system("pause");
#else

  cout << "Press any key to go back to transactions menu...\n";

  cin.ignore();
  cin.get();
#endif
  system("cls");
  ShowManageUsersScreen();
}

void GoBackTransactionScreen() {
#ifdef _WIN32
  system("pause");
#else

  cout << "Press any key to go back to transactions menu...\n";

  cin.ignore();
  cin.get();
#endif
  system("cls");
  ShowTransactionScreen();
}


bool CheckAccessPermission(enUserPermission Permission)
{
    if (CurrentUser.Permission == enUserPermission::ePAll)
        return true;

    if ((Permission & CurrentUser.Permission) == Permission)
        return true;
    else
        return false;

}

stClientData ReadClientRecords(){
    stClientData client;
    cout<<"\nEnter Account Number ";
    getline(cin>>ws,client.AccountNumber);
    while(FindClientByAccountNumber(client.AccountNumber,LoadClientsDataFromFile(ClientFileName),client)){
    cout<<"Account Number "<<client.AccountNumber<<" is not exist ,Enter another Account Number ?";
    getline(cin>>ws,client.AccountNumber);
    }
    cout<<"\nEnter Pin Code :";
    getline(cin,client.PinCode);
    cout<<"\nEnter Name :";
    getline(cin,client.Name);
    cout<<"\nEnter Phone :";
    getline(cin,client.Phone);
    cout<<"\nEnter Balance :";
    cin>>client.AccountBalance;
    return client;
}
void SaveDataLineToFile(string FileName,string DataLine){
    fstream ClientsFile;
    ClientsFile.open(FileName,ios::out|ios::app);
    if(ClientsFile.is_open()){
        ClientsFile<<DataLine<<endl;
        ClientsFile.close();
    }
}
void AddClient(){
    stClientData client=ReadClientRecords();
    SaveDataLineToFile(ClientFileName,ConvertRecordsToDataLine(client));
}
void AddClients(){
    char AddMore='Y';
    do{
     system("cls");
     cout<<"\nAdding New Clients :";
     AddClient();
     cout<<"\nClient Added Successfuly ,Do you Want to add more clients [Y/N]?";
     cin>>AddMore;
    }while(AddMore=='y'||AddMore=='Y');
}
void ShowAddClientsScreen(){
    if (!CheckAccessPermission(enUserPermission::ePAddClients))
    {
        ShowAccesDenied();
        return;
    }
    cout<<"\n----------------------------------";
    cout<<"\n\tAdd Clients\t";
    cout<<"\n----------------------------------";
    AddClients();
    cout<<"\n\n";
    GoBackMainScreen();
}



bool MakeClientForDelete(string AccountNumber,vector<stClientData> &vClients){
for(stClientData &client:vClients){
    if(client.AccountNumber==AccountNumber){
        client.MakeForDelete=true;
        return true;
    }
}
return false;
}
string ReadAccountNumber(){
    string AccountNumber;
    cout<<"\nEnter Account Number :";
    getline(cin>>ws,AccountNumber);
    return AccountNumber;
}
void DeleteClient(){
char Answer='Y';
stClientData client;
vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
string AccountNumber=ReadAccountNumber();
if(FindClientByAccountNumber(AccountNumber,vClients,client)){
    PrintClientCard(client);
    cout<<"\nAre you sure to delete this client [Y/N] ?";
    cin>>Answer;
    if(Answer=='y'||Answer=='Y'){
        MakeClientForDelete(AccountNumber,vClients);
        SaveClientsDataToFile(ClientFileName,vClients);
        vClients = LoadClientsDataFromFile(ClientFileName);
        cout<<"\nClient Deleted successfuly!";
    }
}else {
    cout<<"\nClient With Account Number "<<AccountNumber<<" is not exist";
}

}
void ShowDeleteClientsScreen(){
if (!CheckAccessPermission(enUserPermission::ePDeleteClients))
{
    ShowAccesDenied();
    return;
}
cout<<"\n----------------------------------";
cout<<"\n\tDelete Clients\t";
cout<<"\n----------------------------------";
DeleteClient();
cout<<"\n\n";
GoBackMainScreen();
}




stClientData ChangeClientRecords(string AccountNumber){
stClientData client;
client.AccountNumber=AccountNumber;
cout<<"\nEnter Pin Code :";
getline(cin>>ws,client.PinCode);
cout<<"\nEnter Name :";
getline(cin,client.Name);
cout<<"\nEnter Phone :";
getline(cin,client.Phone);
cout<<"\nEnter Balance :";
cin>>client.AccountBalance;
return client;
}
void UpdateClient(string AccountNumber,vector<stClientData> &vClients){
// for(stClientData &c:vClients){
//     if(FindClientByAccountNumber(AccountNumber,vClients,c)){
//         c=ChangeClientRecords(AccountNumber);
//         break;
//     }
// }
for (stClientData& C : vClients) 
   { 
    if (C.AccountNumber == AccountNumber) 
    { 
     C = ChangeClientRecords(AccountNumber); 
     break; 
    } 
   }
}
void UpdateClientFunction(){
    char Answer='y';
    stClientData client;
    vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
    string AccountNumber=ReadAccountNumber();
    if(FindClientByAccountNumber(AccountNumber,vClients,client)){
        PrintClientCard(client);
        cout<<"Are you Sure To Update This Client Details[Y/N]?";
        cin>>Answer;
        if (Answer=='y'||Answer=='Y')
        {
        UpdateClient(AccountNumber,vClients);
        SaveClientsDataToFile(ClientFileName,vClients);
        cout<<"\nClient is updated Successfuly !";
        vClients = LoadClientsDataFromFile(ClientFileName);
        }
        
    }else {
        cout<<"\nClient With Account Number "<<AccountNumber<<" is not exist!";
    }
}
void ShowUpdateClientsScreen(){
    if (!CheckAccessPermission(enUserPermission::epUpdateClients))
    {
        ShowAccesDenied();
        return;
    }
cout<<"\n----------------------------------";
cout<<"\n\tUpdate Clients\t";
cout<<"\n----------------------------------";
UpdateClientFunction();
cout<<"\n\n";
GoBackMainScreen();    
}



void FindClient(){
    string AccountNumber=ReadAccountNumber();
    vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
    stClientData client;
    if(FindClientByAccountNumber(AccountNumber,vClients,client)){
    cout<<"\nClient Has Found Successfuly !\n";
    PrintClientCard(client);
    }else{
    cout<<"\nClient is not exist !\n";
    }
}
void ShowFindClientsScreen(){
if (!CheckAccessPermission(enUserPermission::ePFindClients))
{
ShowAccesDenied();
return;
}
cout<<"\n----------------------------------";
cout<<"\n\tFind client\t";
cout<<"\n----------------------------------";
FindClient();
cout<<"\n\n";
GoBackMainScreen();   
}


void ShowExitScreen(){
cout<<"\n----------------------------------";
cout<<"\n\tExit\t";
cout<<"\n----------------------------------\n\n";
}


enum enChoices{ClientList=1,addclients=2,DeleteClients=3,UpdateClients=4,FindClients=5,Transaction=6,ManageUsers=7,Exit=8};
short CountOfClients(string FileName){
    fstream ClientsFile;
    string Line="";
    short counter=0;
    ClientsFile.open(FileName,ios::in);
    if(ClientsFile.is_open()){
        while(getline(ClientsFile,Line)){
            counter++;
        }
        ClientsFile.close();
    }
    return counter;
}
void PrintClientData(stClientData client){
    cout<<"| "<<left<< setw(15)<<client.AccountNumber; 
    cout<<"| "<<left<<setw(10)<<client.PinCode;
    cout<<"| "<<left<<setw(30)<<client.Name;
    cout<<"| "<<left<<setw(12)<<client.Phone;
    cout<<"| "<<left<<setw(12)<<client.AccountBalance;
}
void ShowClientsDataScreen(){
    if (!CheckAccessPermission(enUserPermission::ePListClients))
    {
        ShowAccesDenied();
        return;
    }
    cout<<"\n\t\t\t\t\tClient List ("<<CountOfClients(ClientFileName)<<") Client(s)\n";
    cout<<"\n________________________________________________________________________________________________________\n";
    cout << "| " << left << setw(15) << "Account Number"; 
    cout << "| " << left << setw(10) << "Pin Code "; 
    cout << "| " << left << setw(30) << "Client Name"; 
    cout << "| " << left << setw(12) << "Phone "; 
    cout << "| " << left << setw(12) << "Balance "; 
    cout<<"\n________________________________________________________________________________________________________\n";

    vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
    for(const stClientData &client: vClients){
        PrintClientData(client);
        cout<<endl;
    }
    cout<<"\n________________________________________________________________________________________________________\n\n";
    GoBackMainScreen();
}



void DepositeByAccountNumber(string AccountNumber,float DepositeAmount,vector<stClientData> &vClient){
for(stClientData &client:vClient){
if (client.AccountNumber==AccountNumber)
{
client.AccountBalance+=DepositeAmount;
break;
}
}
}
void PerformDeposite(){
vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
string AccountNumber=ReadAccountNumber();
stClientData client;
float DepositeAmount;
char Answer='y';
while (!FindClientByAccountNumber(AccountNumber,vClients,client))
{
cout<<"\nClient with account number "<<AccountNumber<<" is not exist";
AccountNumber=ReadAccountNumber();
}
PrintClientCard(client);
cout<<"\nPlease enter deposite amount ?";
cin>>DepositeAmount;
cout<<"\nAre you sure to perform this transaction [y/n]?";
cin>>Answer;
if(Answer=='y'||Answer=='Y'){
DepositeByAccountNumber(AccountNumber,DepositeAmount,vClients);
cout<<"\nTransaction performed successfuly!\n\n";
SaveClientsDataToFile(ClientFileName,vClients);
vClients = LoadClientsDataFromFile(ClientFileName);
}}
void ShowDepositeScreen(){
cout<<"\n----------------------------------";
cout<<"\n\t\tDeposite Screen\t";
cout<<"\n----------------------------------"; 
PerformDeposite();
cout<<endl;
GoBackTransactionScreen();
}




float ReadWithdrawAmount(stClientData client){
    float amount;
    cout<<"\nEnter Withdraw amount ?";
    cin>>amount;
    while(amount>client.AccountBalance){
        cout<<"\nAmount exceeds the balance ,you can withdraw up to "<<client.AccountBalance;
        cout<<"\nEnter another withdraw amount ?";
        cin>>amount;
    }
    return amount;
}
void WithdrawByAccountNumber(string AccountNumber,float WithdrawAmount,vector<stClientData> &vClient){
for(stClientData &client:vClient){
if (client.AccountNumber==AccountNumber)
{
client.AccountBalance-=WithdrawAmount;
break;
}
}
}
void PerformWithdraw(){
vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
string AccountNumber=ReadAccountNumber();
stClientData client;
float WithdrawAmount;
char Answer='y';
while (!FindClientByAccountNumber(AccountNumber,vClients,client))
{
cout<<"\nClient with account number "<<AccountNumber<<" is not exist";
AccountNumber=ReadAccountNumber();
}
PrintClientCard(client);
WithdrawAmount=ReadWithdrawAmount(client);
cout<<"\nAre you sure to perform this transaction [y/n]?";
cin>>Answer;
if(Answer=='y'||Answer=='Y'){
WithdrawByAccountNumber(AccountNumber,WithdrawAmount,vClients);
SaveClientsDataToFile(ClientFileName,vClients);
vClients = LoadClientsDataFromFile(ClientFileName);
cout<<"\nTransaction performed successfuly!\n\n";

}}
void ShowWithdrawScreen(){
cout<<"\n--------------------------------------------------";
cout<<"\n\t\tWithdraw Screen\t";
cout<<"\n--------------------------------------------------"; 
PerformWithdraw();
GoBackTransactionScreen();
}


void printClientInfo(stClientData client){
cout<<"|"<<left<<setw(15)<<client.AccountNumber;
cout<<"|"<<left<<setw(30)<<client.Name;
cout<<"|"<<left<<setw(12)<<client.AccountBalance;
}
float TotalBalancesFunction(string FileName){
float TotalBalances;
vector<stClientData> vClients=LoadClientsDataFromFile(FileName);
for(stClientData client:vClients){
    TotalBalances+=client.AccountBalance;
}
return TotalBalances;
}
void ShowTotalBalancesScreen(){
cout<<"\n\t\t\t\t\tBalances List ("<<CountOfClients(ClientFileName)<<") Client(s)\n";
cout<<"\n________________________________________________________________________________________________________\n";
cout<<"|"<<left<<setw(15)<<"Account Number";
cout<<"|"<<left<<setw(30)<<"Name";
cout<<"|"<<left<<setw(12)<<"Balance";
cout<<"\n________________________________________________________________________________________________________\n";
vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
for(stClientData client:vClients){
printClientInfo(client);
cout<<endl;
}
cout<<"\n________________________________________________________________________________________________________\n";
cout<<"\n\n\t\t\t\t\t\t\t\tTotal Balances= ";
printf("%.5f",TotalBalancesFunction(ClientFileName));
cout<<endl;
GoBackTransactionScreen();
}



short ReadTransActionsMenueOptions() {
  cout << "Enter what do you want to do [1/4]\n";
  short Choice;
  cin >> Choice;
  while (cin.fail() || (Choice < 1 || Choice > 4)) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid Choice please try again\n";
    cout << "Enter what do you want to do[1/4]\n";
    cin >> Choice;
  }
  return Choice;
}

void ShowMainScreen();
enum enChoicesOfTransaction{Deposite=1,Withdraw=2,TotalBalances=3,MainMenu=4};
void HeaderOfTransactionScreen(){
cout<<"\n----------------------------------";
cout<<"\n\t\tTransaction\t";
cout<<"\n----------------------------------";
cout<<"\n\t[1]Deposite";
cout<<"\n\t[2]Withdraw";
cout<<"\n\t[3]Total Balances";
cout<<"\n\t[4]Main Menu";
cout<<"\n----------------------------------";
}
void ShowTransactionScreen(){
if (!CheckAccessPermission(enUserPermission::ePTransActions))
    {
        ShowAccesDenied();
        return;
    }
HeaderOfTransactionScreen();
short choice=ReadTransActionsMenueOptions();
switch((enChoicesOfTransaction)choice){
    case enChoicesOfTransaction::Deposite:
    system("cls");
    ShowDepositeScreen();
    break;
    case enChoicesOfTransaction::Withdraw:
    system("cls");
    ShowWithdrawScreen();
    break;
    case enChoicesOfTransaction::TotalBalances:
    system("cls");
    ShowTotalBalancesScreen();
    break;
    default:
    system("cls");
    ShowMainScreen();
}
}





stUserData ConvertUserDataLineToRecords(string line,string Separator="#//#"){
    stUserData user;
    vector<string> vRecords=SplitString(line,Separator);
    user.UserName=vRecords[0];
    user.Password=vRecords[1];
    user.Permission=stoi(vRecords[2]);
    return user;
}
vector<stUserData> LoadUsersDataFromFile(string FileName){
vector<stUserData> vUsers;
fstream UsersFile;
string line;
stUserData user;
UsersFile.open(FileName,ios::in);
if(UsersFile.is_open()){
    while(getline(UsersFile,line)){
    user=ConvertUserDataLineToRecords(line);
    vUsers.push_back(user);
    }
UsersFile.close();
}
return vUsers;
}
string ConvertRecordsToUserDataLine(stUserData user,string Separator="#//#"){
    string line;
    line+=user.UserName+Separator;
    line+=user.Password+Separator;
    line+=to_string(user.Permission);
    return line;
}
vector<stUserData> SaveUsersDataToFile(string FileName,vector<stUserData> vUsers){
fstream UsersFile;
string line;
UsersFile.open(FileName,ios::out);
if(UsersFile.is_open()){
    for(stUserData &u:vUsers){
        if(u.MakeForDelete==false){
        line=ConvertRecordsToUserDataLine(u);
            UsersFile<<line<<endl;
        }}
UsersFile.close();
}
return vUsers;
}


bool FindUserByUserName(string UserName,vector<stUserData> vUsers,stUserData user){
if(vUsers.size()>0){
for(stUserData u:vUsers){
    if(UserName==u.UserName){
        user=u;
        return true;
    }
}}
return false;
}
void PrintUserCard(stUserData user){
    cout<<"\n\n---------------------------------------------\n";
    cout<<"\nUser Name  :"<<user.UserName;
    cout<<"\nPassword   :"<<user.Password;
    cout<<"\nPermission :"<<user.Permission;
    cout<<"\n---------------------------------------------\n\n";
}



void PrintUserData(stUserData user){
    cout<<"| "<<left<< setw(23)<<user.UserName; 
    cout<<"| "<<left<<setw(23)<<user.Password;
    cout<<"| "<<left<<setw(10)<<user.Permission;
}

void ShowUsersListScreen(){
cout<<"\n\t\t\t\t\tUser List ("<<") User(s)\n";
    cout<<"\n________________________________________________________________________________________________________\n";
    cout << "| " << left << setw(23) << "User Name"; 
    cout << "| " << left << setw(23) << "Password"; 
    cout << "| " << left << setw(10) << "Permission"; 
    cout<<"\n________________________________________________________________________________________________________\n";

    vector<stUserData> vUsers=LoadUsersDataFromFile(UsersFileName);
    for(const stUserData &u: vUsers){
        PrintUserData(u);
        cout<<endl;
    }
    cout<<"\n________________________________________________________________________________________________________\n\n";
    GoManageUsersScreen();
}


int ReadPermission(){
    int Permission=0;
    char Answer='y';
    cout<<"\nDo you want to give full access ?[y\n]";
    cin>>Answer;
    if(Answer=='y'||Answer=='Y')
    return -1;
    cout << "Do you want to give accsess to : \n";
    cout << "Show Client List?(y/n)\n";
    cin >> Answer;
    if(Answer=='y'||Answer=='Y')
    Permission+=enUserPermission::ePListClients;
    cout << "Do you want to give accsess to : \n";
    cout << "Add New Client?(y/n)\n";
    cin >> Answer;
    if(Answer=='y'||Answer=='Y')
    Permission+=enUserPermission::ePAddClients;
    cout << "Do you want to give accsess to : \n";
    cout << "Delete Client?(y/n)\n";
    cin >> Answer;
    if(Answer=='y'||Answer=='Y')
    Permission+=enUserPermission::ePDeleteClients;
    cout << "Do you want to give accsess to : \n";
    cout << "Update Client List?(y/n)\n";
    cin >> Answer;
    if(Answer=='y'||Answer=='Y')
    Permission+=enUserPermission::epUpdateClients;
    cout << "Do you want to give accsess to : \n";
    cout << "Find Client List?(y/n)\n";
    cin >> Answer;
    if(Answer=='y'||Answer=='Y')
    Permission+=enUserPermission::ePFindClients;
    cout << "Do you want to give accsess to : \n";
    cout << "Tranaction ?(y/n)\n";
    cin >> Answer;
    if(Answer=='y'||Answer=='Y')
    Permission+=enUserPermission::ePTransActions;
    cout << "Do you want to give accsess to : \n";
    cout << "Manage User?(y/n)\n";
    cin >> Answer;
    if(Answer=='y'||Answer=='Y')
    Permission+=enUserPermission::ePManageUsers;
    return Permission;
}

stUserData ReadUserRecords(){
    stUserData user;
    cout<<"\nEnter User Name ";
    getline(cin>>ws,user.UserName);
    while(FindUserByUserName(user.UserName,LoadUsersDataFromFile(UsersFileName),user)){
    cout<<"User Name"<<user.UserName<<" is exist ,Enter another User Name?";
    getline(cin>>ws,user.UserName);
    }
    cout<<"\nEnter Password :";
    getline(cin,user.Password);
    cout<<"\nDo you want to give full access ?";
    user.Permission=ReadPermission();
    return user;
}
void AddUserFun(){
    stUserData user=ReadUserRecords();
    SaveDataLineToFile(UsersFileName,ConvertRecordsToUserDataLine(user));
}
void AddUsers(){
    char AddMore='Y';
    do{
     system("cls");
     cout<<"\nAdding New Users :";
     AddUserFun();
     cout<<"\nUser Added Successfuly ,Do you Want to add more Users [Y/N]?";
     cin>>AddMore;
    }while(AddMore=='y'||AddMore=='Y');
}
void ShowAddUsersScreen(){
    cout<<"\n----------------------------------";
    cout<<"\n\tAdd Users\t";
    cout<<"\n----------------------------------";
    AddUsers();
    cout<<"\n\n";
    GoManageUsersScreen();
}

bool MakeUserForDelete(string userName,vector<stUserData> &vUsers){
for(stUserData &u:vUsers){
    if(u.UserName==userName){
        u.MakeForDelete=true;
        return true;
    }
}
return false;
}
string ReadUserName(){
    string UserName;
    cout<<"\nEnter User Name:";
    getline(cin>>ws,UserName);
    return UserName;
}
void DeleteUserFun(){
char Answer='Y';
stUserData user;
vector<stUserData> vUsers=LoadUsersDataFromFile(UsersFileName);
string UserName=ReadUserName();
if(FindUserByUserName(UserName,vUsers,user)){
    PrintUserCard(user);
    cout<<"\nAre you sure to delete this user [Y/N] ?";
    cin>>Answer;
    if(Answer=='y'||Answer=='Y'){
        MakeUserForDelete(UserName,vUsers);
        SaveUsersDataToFile(UserName,vUsers);
        vUsers = LoadUsersDataFromFile(UsersFileName);
        cout<<"\nUser Deleted successfuly!";
    }
}else {
    cout<<"\nUser With User Name "<<UserName<<" is not exist";
}

}
void ShowDeleteUsersScreen(){
cout<<"\n----------------------------------";
cout<<"\n\tDelete  Users\t";
cout<<"\n----------------------------------";
DeleteUserFun();
cout<<"\n\n";
GoManageUsersScreen();
}


stUserData ChangeUserRecords(string UserName){
stUserData user;
user.UserName=UserName;
cout<<"\nEnter new Pasword :";
getline(cin>>ws,user.Password);
cout<<"\nEnter Permission :";
user.Permission=ReadPermission();
return user;
}
void UpdateUserFun(string UserName,vector<stUserData> &vUsers){
// for(stClientData &c:vClients){
//     if(FindClientByAccountNumber(AccountNumber,vClients,c)){
//         c=ChangeClientRecords(AccountNumber);
//         break;
//     }
// }
for (stUserData& u: vUsers) 
   { 
    if (u.UserName== UserName) 
    { 
     u = ChangeUserRecords(UserName); 
     break; 
    } 
   }
}
void UpdateUserFunction(){
    char Answer='y';
    stUserData user;
    vector<stUserData> vUsers=LoadUsersDataFromFile(UsersFileName);
    string UserName=ReadUserName();
    if(FindUserByUserName(UserName,vUsers,user)){
        PrintUserCard(user);
        cout<<"Are you Sure To Update This User Details[Y/N]?";
        cin>>Answer;
        if (Answer=='y'||Answer=='Y')
        {
        UpdateUserFun(UserName,vUsers);
        SaveUsersDataToFile(UsersFileName,vUsers);
        cout<<"\nClient is updated Successfuly !";
        vUsers = LoadUsersDataFromFile(UsersFileName);
        }
        
    }else {
        cout<<"\nUser With User Name "<<UserName<<" is not exist!";
    }
}
void ShowUpdateUsersScreen(){
cout<<"\n----------------------------------";
cout<<"\n\tUpdate Users\t";
cout<<"\n----------------------------------";
UpdateUserFunction();
cout<<"\n\n";
GoManageUsersScreen();    
}



void FindUserFun(){
    string UserName=ReadUserName();
    vector<stUserData> vUsers=LoadUsersDataFromFile(UsersFileName);
    stUserData user;
    if(FindUserByUserName(UserName,vUsers,user)){
    cout<<"\nUser Has Found Successfuly !\n";
    PrintUserCard(user);
    }else{
    cout<<"\nUser is not exist !\n";
    }
}
void ShowFindUsersScreen(){
cout<<"\n----------------------------------";
cout<<"\n\tFind Users\t";
cout<<"\n----------------------------------";
FindUserFun();
cout<<"\n\n";
GoManageUsersScreen();   
}

short ReadManageUserOptions() {
  short Choice = 0;
  cout << "__________________________\n";
  cout << "Choose what do you want to do?[1-6]\n";
  cout << endl;
  cin >> Choice;
  while (cin.fail() || (Choice < 1 || Choice > 6)) {

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input \n";
    cout << "Choose what do you want to do?[1-6]";
    cin >> Choice;
  }
  return Choice;
}

enum enChoicesOfManageUsers{UserList=1,AddUser=2,DeleteUser=3,UpdateUser=4,FindUser=5};
void HeaderOfManageUsersScreen(){
cout<<"\n---------------------------------------------";
    cout<<"---------------------------------------------\n";
    cout<<"\t\t\t\tManage User Menue Screen\t\t\t\t";
    cout<<"\n---------------------------------------------";
    cout<<"---------------------------------------------\n";
    cout<<"\n\t\t[1]List Users.";
    cout<<"\n\t\t[2]Add New User.";
    cout<<"\n\t\t[3]Delete User.";
    cout<<"\n\t\t[4]Update User.";
    cout<<"\n\t\t[5]Find user.";
    cout<<"\n\t\t[6]Main Menue.";
    cout<<"\n---------------------------------------------";
    cout<<"---------------------------------------------\n\n";

}
void Login();
void ShowManageUsersScreen(){
    if (!CheckAccessPermission(enUserPermission::ePManageUsers))
    {
        ShowAccesDenied();
        return;
    }
HeaderOfManageUsersScreen();
short choice=ReadManageUserOptions();
switch((enChoicesOfManageUsers)choice){
    case enChoicesOfManageUsers::UserList:
    system("cls");
    ShowUsersListScreen();
    break;
    case enChoicesOfManageUsers::AddUser:
    system("cls");
    ShowAddUsersScreen();
    break;
    case enChoicesOfManageUsers::DeleteUser:
    system("cls");
    ShowDeleteUsersScreen();
    break;
    case enChoicesOfManageUsers::UpdateUser:
    system("cls");
    ShowUpdateUsersScreen();
    break;
    case enChoicesOfManageUsers::FindUser:
    system("cls");
    ShowFindUsersScreen();
    break;
    default:
    system("cls");
    ShowMainScreen();
}
}

short ReadMainMenueOptions() {
  short Choice = 0;
  cout << "__________________________\n";
  cout << "Choose what do you want to do?[1-8]\n";
  cout << endl;
  cin >> Choice;
  while (cin.fail() || (Choice < 1 || Choice > 8)) {

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input \n";
    cout << "Choose what do you want to do?[1-8]";
    cin >> Choice;
  }
  return Choice;
}
void ShowAccesDenied(){
    cout << "_______________________\n";
    cout << "Accsess Denied\n";
    cout << "You do not have permission to do this.\n";
    cout << "Please contact your admin.\n";
    cout << "_______________________\n";
    GoBackMainScreen();
}
void PerformMainMenu(enChoices Choice){
switch (Choice)
    {
    case enChoices::ClientList:
    {
        system("cls");
        ShowClientsDataScreen();
        GoBackMainScreen();
        break;
    }
    case enChoices::addclients:
        system("cls");
        ShowAddClientsScreen();
        GoBackMainScreen();
        break;

    case enChoices::DeleteClients:
        system("cls");
        ShowDeleteClientsScreen();
        GoBackMainScreen();
        break;

    case enChoices::UpdateClients:
        system("cls");
        ShowUpdateClientsScreen();
        GoBackMainScreen();
        break;

    case enChoices::FindClients:
        system("cls");
        ShowFindClientsScreen();
        GoBackMainScreen();
        break;

    case enChoices::Transaction:
        system("cls");
        ShowTransactionScreen();
        break;

    case enChoices::ManageUsers:
        system("cls");
        ShowManageUsersScreen();
        break;

    default:
        system("cls");
        Login();

        break;
    }

}


void HeaderOfMainScreen (){
    cout<<"\n---------------------------------------------";
    cout<<"---------------------------------------------\n";
    cout<<"\t\t\t\tMain Menu\t\t\t\t";
    cout<<"\n---------------------------------------------";
    cout<<"---------------------------------------------\n";
    cout<<"\n\t\t[1]Show Clients List.";
    cout<<"\n\t\t[2]Add Clients.";
    cout<<"\n\t\t[3]Delete Clients.";
    cout<<"\n\t\t[4]Update Clients.";
    cout<<"\n\t\t[5]Find Clients.";
    cout<<"\n\t\t[6]Transaction.";
    cout<<"\n\t\t[7]Manage Users.";
    cout<<"\n\t\t[8]Exit.";
    cout<<"\n---------------------------------------------";
    cout<<"---------------------------------------------\n\n";
}


void ShowMainScreen(){
    HeaderOfMainScreen();
    enChoices Choice=(enChoices)ReadMainMenueOptions();
    PerformMainMenu(Choice);
}

// switch ((enChoices)Choice)
//     {
//       case enChoices::ClientList:
//       system("cls");
//       ShowClientsDataScreen();
//       break;
//       case enChoices::addclients:
//       system("cls");
//       ShowAddClientsScreen();
//       break;
//       case enChoices::DeleteClients:
//       system("cls");
//       ShowDeleteClientsScreen();
//       break;
//       case enChoices::UpdateClients:
//       system("cls");
//       ShowUpdateClientsScreen();
//       break;
//       case enChoices::FindClients:
//       system("cls");
//       ShowFindClientsScreen();
//       break;
//       case enChoices::Transaction:
//       system("cls");
//       ShowTransactionScreen();
//       break;
//       case enChoices::ManageUsers:
//       system("cls");
//       ShowManageUsersScreen();
//       break;
//       default:
//       system("cls");
//       Login();
//     }


void HeaderOfLoginScreen(){
    cout<<"----------------------------------\n";
    cout<<"\tLogin Screen\n";
    cout<<"----------------------------------\n";
}

bool IsValidUserNameAndPassword(stUserData &user){
    vector<stUserData> vUsers=LoadUsersDataFromFile(UsersFileName);
    for(stUserData &u:vUsers){
        if(user.UserName==u.UserName){
            if(user.Password==u.Password){
            user=u;
            return true;
            }
        }
    }
    return false;
}
void Login(){
    HeaderOfLoginScreen();
    do{
    cout<<"\nEnter user name ?";
    getline(cin>>ws,CurrentUser.UserName);
    cout<<"\nEnter PassWord?";
    getline(cin>>ws,CurrentUser.Password);
    if(IsValidUserNameAndPassword(CurrentUser)){
    system("cls");
    ShowMainScreen();
    }else{
    system("cls");
    cout<<"\nInvalid User name //password!";
    }
    }while(!IsValidUserNameAndPassword(CurrentUser));
    
}


int main(){
Login();
system("pause>0");
}