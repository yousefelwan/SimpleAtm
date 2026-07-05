
#include <iostream>
#include<string>
#include<vector>
#include<fstream>
#include<iomanip>
using namespace std;
void AtmMainMenuScreen();
void Login();
void GoBackToAtmMenu();
struct sClient
{
	string AccountNumber;
	string PinCode;
	string Name;
	string Phone;
	double AccountBalance;
	bool MarkForDelete = false;
};
const string ClientsFileName = "Clients.txt";
sClient CurrentClient;
enum EnwhatDoyouWent{QuickWithDraw=1,NormalWithDraw,Deposite,CheckBalance,Logout};
void GoBackToAtmMenu();
void GoBackToAtmMenu() {
	
	cout << "\n\n Prese any key to Back Atm MainMenu" << endl;
	
	system("pause>0");
	AtmMainMenuScreen();





}



string ReadAcountNumber() {
	cout << "Please Enter Acount Number ?" << endl;
	string Acountnum; cin >> Acountnum;
	return Acountnum;
}
string ReadPinCode() {
	cout << "Please Enter PinCode ?" << endl;
	string Pin; cin >> Pin;
	return Pin;
}

vector<string>SplitString(string text, string demli) {
	short  pos = 0;
	vector<string>vstring;
	string sword = "";
	while ((pos = text.find(demli)) != string::npos) {
		sword = text.substr(0, pos);
		if (sword != "") {
			vstring.push_back(sword);
		}
		text.erase(0, pos + demli.length());
	}
	if (text != "") {
		vstring.push_back(text);
	}
	return vstring;



}
sClient ConvertLinetoRecord(string Line, string  Seperatortor = "#//#") {
	sClient Client;
	vector<string> vClientData;
	vClientData = SplitString(Line, Seperatortor);
	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);//cast string to

	return Client;






}
vector<sClient> LoadFromFile(string filename) {
	vector<sClient>VsClinets;
	fstream file;
	file.open(filename, ios::in);
	if (file.is_open()) {
		string  line = "";
		sClient client;
		while (getline(file, line)) {
			client = ConvertLinetoRecord(line);
			VsClinets.push_back(client);

		}
		file.close();


	}
	return VsClinets;



}
bool FindClientUsingAcountNum(string Acountnum,  sClient& client) {

	vector<sClient>Vsclient = LoadFromFile(ClientsFileName);
	for (sClient& c : Vsclient) {
		if (c.AccountNumber == Acountnum) {
			client = c;
			return true;
		}

	}
	return false;

}
bool VaildAcount(string pin, string accountnumbern, sClient& client) {

	if (FindClientUsingAcountNum(accountnumbern, client)) {
		if (client.PinCode == pin)
			return true;

	}
	return false;

}
short ChooseWithDrawOp() {
	cout << "Choose What Do You Went ? [1 to 9]? " << endl;
	short choose; cin >> choose;
	return choose;



}

void CheckBalanceScreen() {
	cout << "=========================================================" << endl;
	cout << "=========================================================" << endl;
	cout << "                 CheckBalance Screen                    " << endl;
	cout << "=========================================================" << endl;
	cout << "=========================================================" << endl;
	cout << "Your Balance is : " << CurrentClient.AccountBalance << endl;


 }
string ConcvertRecordtoLine(sClient c1, string Seperatortor = "#//#") {
	string line = "";
	line += c1.AccountNumber + Seperatortor;
	line += c1.PinCode + Seperatortor;
	line += c1.Name + Seperatortor;
	line += c1.Phone + Seperatortor;
	line += to_string(c1.AccountBalance);
	return line;


}
void SaveCleintsDataToFile(vector<sClient>Vsclient, string filename) {
	fstream f1;

	f1.open(filename, ios::out);
	if (f1.is_open()) {
		string line = "";
		for (sClient& s : Vsclient) {
			if (s.MarkForDelete == false) {
				line = ConcvertRecordtoLine(s);
				f1 << line << endl;

			}


		}

		f1.close();

	}
	


}
bool DepositBalanceToClientBy(double Amount, vector <sClient>& vClients)
	
{
	char Answer = 'n';
	cout << "\n\nAre you sure you want perfrom this transaction?y / n ? ";

	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == CurrentClient.AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveCleintsDataToFile(vClients,ClientsFileName);
				cout << "\n\nDone Successfully. New balance is: " << C.AccountBalance;
					
				return true;
			}
		}
		return false;
	}
}

void performWithDrawOp(short choose) {
	if (choose == 9) { 
		AtmMainMenuScreen();
		return;
	}

	
	short WithdrawAmount = 0;
	switch (choose) {
	case 1: WithdrawAmount = 20; break;
	case 2: WithdrawAmount = 50; break;
	case 3: WithdrawAmount = 100; break;
	case 4: WithdrawAmount = 200; break;
	case 5: WithdrawAmount = 400; break;
	case 6: WithdrawAmount = 600; break;
	case 7: WithdrawAmount = 800; break;
	case 8: WithdrawAmount = 1000; break;
	default:
		cout << "\nInvalid Choice!\n";
		return;
	}

	
	while (WithdrawAmount > CurrentClient.AccountBalance) {
		cout << "\nAmount exceeds your balance! Your balance is: " << CurrentClient.AccountBalance<<"Make anthorchoose ";
		

		WithdrawAmount = ChooseWithDrawOp();
	}
	vector<sClient>n= LoadFromFile(ClientsFileName);;
	
	if (DepositBalanceToClientBy(-1 * WithdrawAmount, n)) {
		CurrentClient.AccountBalance -= WithdrawAmount;
	}
}

void DepoSite( ) {

	
	double Depositeammount;
	
	

	cout << "please enter amount doyouwent to Deposite" << endl;
	cin >> Depositeammount;
	while (Depositeammount < 0) {
		cout << "\nThe Depostie Must Be Postievie: ";
		cout << "\nPlease enter another amount: ";
		cin >> Depositeammount;
	}
	vector<sClient>n = LoadFromFile(ClientsFileName);;
	if (DepositBalanceToClientBy(Depositeammount, n)) {
		CurrentClient.AccountBalance += Depositeammount;
	}


}
int chooseNormalWithDrawOp() {
	short x=0;
	do {
		cout << "Enter any amount multiple of 5's" << endl;
		 cin >> x;


	} while (x % 5 != 0);

		return x;



}
void WithDraw() {

	
	double Withdraww=chooseNormalWithDrawOp();
	


	
	while (Withdraww > CurrentClient.AccountBalance) {
		cout << "\nAmount exceeds your balance! Your balance is: " << CurrentClient.AccountBalance;
		
		Withdraww = chooseNormalWithDrawOp();
	}
	
	vector<sClient>n = LoadFromFile(ClientsFileName);;

	if (DepositBalanceToClientBy(-1 * Withdraww, n)) {
		CurrentClient.AccountBalance -= Withdraww;
	}
}
void DepositeScrean() {
	cout << "==================================================================================" << endl;
	cout << setw(50) << "Deposite Screen " << endl;
	cout << "==================================================================================" << endl;

	vector<sClient> v = LoadFromFile(ClientsFileName);
	DepoSite( );
}
void  NormalWithDrawScreen() {
	cout << "=========================================================" << endl;
	cout << "=========================================================" << endl;
	cout << "                 Normal WithDrawScreen                   " << endl;
	cout << "=========================================================" << endl;
	cout << "=========================================================" << endl;
	vector<sClient>s = LoadFromFile(ClientsFileName);
	WithDraw();





}
void QuickWithDrawScreen() {
	cout << "=========================================================" << endl;
	cout << "=========================================================" << endl;
	cout << "                 Quick WithDraw                   " << endl;
	cout << "=========================================================" << endl;
	cout << "=========================================================" << endl;
	cout << setw(7) << "[1] 20" << "\t" << "[2] 50" << endl;
	cout << setw(7) << "[3] 100" << "\t" << "[4] 200" << endl;
	cout << setw(7) << "[5] 400" << "\t" << "[6] 600" << endl;
	cout << setw(7) << "[7] 800" << "\t" << "[8] 1000" << endl;
	cout << setw(7) << "[9] exit" << endl;
	cout << "Your Balance is : " << CurrentClient.AccountBalance << endl;
	performWithDrawOp(ChooseWithDrawOp());






}


short ChooseAtmMenuOp() {
	cout << "Choose What Do You Went ? [1 to 5]? " << endl;
	short choose; cin >> choose;
	return choose;



}
void PerformAtmMenuOp(EnwhatDoyouWent what) {

	switch (what) {
	   case QuickWithDraw:
		system("cls");
		QuickWithDrawScreen();
		GoBackToAtmMenu();
		break;
	   case EnwhatDoyouWent::NormalWithDraw:
		   system("cls");
		   NormalWithDrawScreen();
		   GoBackToAtmMenu();
		   break;
	   case EnwhatDoyouWent::Deposite:
		   system("cls");
		   DepositeScrean();
		   GoBackToAtmMenu();
		   break;
	   case EnwhatDoyouWent::CheckBalance:
		   system("cls");
		   CheckBalanceScreen();
		   GoBackToAtmMenu();
		   break;
	   case EnwhatDoyouWent::Logout:
		   Login();
		   
		   break;









	}









}


void AtmMainMenuScreen() {

	cout << "=========================================================" << endl;
	cout << "=========================================================" << endl;
	cout << "                 Atm Main Menu Screen                    " << endl;
	cout << "=========================================================" << endl;
	cout << "=========================================================" << endl;
	cout << setw(8)<<"[1]"  << " Quick WithDraw " << endl;
	cout << setw(8) << "[2]" << "Normal WithDraw   " << endl;
	cout << setw(8) << "[3]"  << " Deposite   " << endl;
	cout << setw(8) << "[4]" << " Check Balance  " << endl;
	cout << setw(8) << "[5]" << " Logout   " << endl;

	cout << "=========================================================" << endl;
	cout << "=========================================================" << endl;
	PerformAtmMenuOp((EnwhatDoyouWent)ChooseAtmMenuOp());

}
void Login() {
	bool LoginFailed = false;
	sClient client;
	do {
		system("cls");

		cout << "---------------------------------------------------------" << endl;
		cout << "                        Login Screen                     " << endl;
		cout << "---------------------------------------------------------" << endl;
		string AcountNumber = ReadAcountNumber();
		string Pincode = ReadPinCode();
		
		LoginFailed = !VaildAcount(Pincode, AcountNumber, client);
		if (LoginFailed)
			cout << "InValid Acount Number/Pincode " << endl;

	} while (LoginFailed);
	CurrentClient = client;
	AtmMainMenuScreen();
	



}

int main()
{
	Login();
}

