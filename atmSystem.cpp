#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>
using namespace std;
const string ClientFileName="../Clients1.txt";
struct stClientData{
string AccountNumber,PinCode,Name,Phone="";
float AccountBalance=0;
bool MakeForDelete=false;
};
stClientData CurrentClient;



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
void ShowAtmScreen();
void GoAtmMainMenueScreen() {
#ifdef _WIN32
  system("pause");
#else

  cout << "Press any key to go back to transactions menu...\n";

  cin.ignore();
  cin.get();
#endif
  system("cls");
  ShowAtmScreen();
}

void HeaderOfQuickWithdrawScreen(){
cout<<"\n----------------------------------";
cout<<"\n\tQuick Withdraw\t";
cout<<"\n----------------------------------";
cout<<"\n\t[1] 20\t\t[2] 50";
cout<<"\n\t[3] 100\t\t[4] 200";
cout<<"\n\t[5] 400\t\t[6] 600";
cout<<"\n\t[7] 800\t\t[8] 1000";
cout<<"\n\t[9] Exit";
cout<<"\n----------------------------------"; 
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

short ReadQuickWithdrawOption(){

    short Choice = 0;
    while (Choice < 1 || Choice>9)
    {
        cout << "\nChoose what to do from [1] to [9] ? ";
        cin >> Choice;
    }

    return Choice;

}
short getQuickWithDrawAmount(short QuickWithDrawOption){
    switch(QuickWithDrawOption){
        case 1:
        return 20;
        case 2:
        return 50;
        case 3:
        return 100;
        case 4:
        return 200;
        case 5:
        return 400;
        case 6:
        return 600;
        case 7:
        return 800;
        case 8:
        return 1000;
        default:
        return 0;
    }
}

void PerformQuickWithdraw(short Choice){
short WithdrawAmount=getQuickWithDrawAmount(Choice);
char Answer='y';
if(Choice==9){
 system("cls");
 ShowAtmScreen();
 return;   
}
if(WithdrawAmount>CurrentClient.AccountBalance){
cout << "\nThe amount exceeds your balance, make another choice.\n";
GoAtmMainMenueScreen();
return;
}else{
cout<<"\nAre you sure you want to perform this transaction ?[Y\\N]";
cin>>Answer;
if(Answer=='y'||Answer=='Y'){
vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
WithdrawByAccountNumber(CurrentClient.AccountNumber,WithdrawAmount,vClients);
SaveClientsDataToFile(ClientFileName,vClients);
vClients = LoadClientsDataFromFile(ClientFileName);
}}
cout<<"\nDone Successfuly ,New Balance is :"<<CurrentClient.AccountBalance;
}

void ShowQuickWithdrawScreen(){
    HeaderOfQuickWithdrawScreen();
    cout<<"\nYour Balance is :"<<CurrentClient.AccountBalance<<endl;
    short Choice=ReadQuickWithdrawOption();
    PerformQuickWithdraw(Choice);
    cout<<endl;
    GoAtmMainMenueScreen();
}




float ReadNormalWithdrawAmount(stClientData client){
    float amount;
    cout<<"\nEnter Withdraw amount ?";
    cin>>amount;
    while(amount>client.AccountBalance){
        cout<<"\nAmount exceeds the balance ,you can withdraw up to "<<client.AccountBalance;
        cout<<"\nEnter another withdraw amount ?";
        cin>>amount;
    }
    while((int(amount)%5)!=0){
        cout<<"\nEnter an amount multiple of 5's?";
        cin>>amount;
    }
    return amount;
}

void PerformWithdraw(){
vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
float WithdrawAmount;
char Answer='y';
WithdrawAmount=ReadNormalWithdrawAmount(CurrentClient);
cout<<"\nAre you sure to perform this transaction [y//n]?";
cin>>Answer;
if(Answer=='y'||Answer=='Y'){
WithdrawByAccountNumber(CurrentClient.AccountNumber,WithdrawAmount,vClients);
SaveClientsDataToFile(ClientFileName,vClients);
vClients = LoadClientsDataFromFile(ClientFileName);
cout<<"\nDone Successfuly ,New Balance is :"<<CurrentClient.AccountBalance;

}}
void ShowWithdrawScreen(){
cout<<"\n--------------------------------------------------";
cout<<"\n\tWithdraw Screen\t";
cout<<"\n--------------------------------------------------"; 
PerformWithdraw();
cout<<endl;
GoAtmMainMenueScreen();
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
float DepositeAmount;
char Answer='y';
cout<<"\nPlease enter deposite amount ?";
cin>>DepositeAmount;
cout<<"\nAre you sure to perform this transaction [y//n]?";
cin>>Answer;
if(Answer=='y'||Answer=='Y'){
DepositeByAccountNumber(CurrentClient.AccountNumber,DepositeAmount,vClients);
SaveClientsDataToFile(ClientFileName,vClients);
vClients = LoadClientsDataFromFile(ClientFileName);
cout<<"\nDone Successfuly ,New Balance is :"<<CurrentClient.AccountBalance;
}}
void ShowDepositeScreen(){
cout<<"\n----------------------------------";
cout<<"\n\tDeposite Screen\t";
cout<<"\n----------------------------------"; 
PerformDeposite();
cout<<endl;
GoAtmMainMenueScreen();
}


void ShowCheckBalanceScreen(){
cout<<"\n----------------------------------";
cout<<"\n\tCheck Balance Screen\t";
cout<<"\n----------------------------------"; 
cout<<"\nYour Balance is :"<<CurrentClient.AccountBalance;
cout<<endl;
GoAtmMainMenueScreen();    
}





short ReadAtmMenueOptions() {
  cout << "Enter what do you want to do [1/5]\n";
  short Choice;
  cin >> Choice;
  while (cin.fail() || (Choice < 1 || Choice > 5)) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid Choice please try again\n";
    cout << "Enter what do you want to do[1/5]\n";
    cin >> Choice;
  }
  return Choice;
}

enum enChoicesOfAtm{
eQuickWithdraw=1 ,eNormalWithdraw=2,eDeposite=3,eCheckBalance=4,eLogout=5
};

void HeaderOfAtmScreen(){
cout<<"\n----------------------------------";
cout<<"\n\tAtm Main Menue Screen\t";
cout<<"\n----------------------------------";
cout<<"\n\t[1]Quick Withdraw";
cout<<"\n\t[2]Normal Withdraw";
cout<<"\n\t[3]Depoite";
cout<<"\n\t[4]Check Balance";
cout<<"\n\t[5]Logout";
cout<<"\n----------------------------------\n\n";
}
void Login();
void ShowAtmScreen(){
HeaderOfAtmScreen();
short choice=ReadAtmMenueOptions();
switch((enChoicesOfAtm)choice){
    case enChoicesOfAtm::eQuickWithdraw:
    system("cls");
    ShowQuickWithdrawScreen();
    break;
    case enChoicesOfAtm::eNormalWithdraw:
    system("cls");
    ShowWithdrawScreen();
    break;
    case enChoicesOfAtm::eDeposite:
    system("cls");
    ShowDepositeScreen();
    break;
    case enChoicesOfAtm::eCheckBalance:
    system("cls");
    ShowCheckBalanceScreen();
    break;
    default:
    system("cls");
    Login();
    
}
}

void HeaderOfLoginScreen(){
    cout<<"----------------------------------\n";
    cout<<"\tLogin Screen\n";
    cout<<"----------------------------------\n";
}

bool IsValidAccountNumberAndPinCode(stClientData &client){
    vector<stClientData> vClients=LoadClientsDataFromFile(ClientFileName);
    for(stClientData &c:vClients){
        if(c.AccountNumber==client.AccountNumber){
            if(c.PinCode==client.PinCode){
            client=c;
            return true;
            }
        }
    }
    return false;
}
void Login(){
    HeaderOfLoginScreen();
    do{
    cout<<"\nEnter Account Number ?";
    getline(cin>>ws,CurrentClient.AccountNumber);
    cout<<"\nEnter PassWord?";
    getline(cin>>ws,CurrentClient.PinCode);
    if(IsValidAccountNumberAndPinCode(CurrentClient)){
    system("cls");
    ShowAtmScreen();
    }else{
    system("cls");
    cout<<"\nInvalid User name //password!";
    }
    }while(!IsValidAccountNumberAndPinCode(CurrentClient));
    
}
int main(){
Login();
}