#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
#include<cctype>
#include<fstream>

using namespace std;

const string ClientsFileName = "Clients.txt";
const string UsersFileName = "Users.txt";
enum enMainMenueOptions
{
	eListClients = 1,
	eAddNewClient = 2,
	eDeleteClient = 3,
	eUpdateClient = 4,
	eFindClient = 5,
	eShowtransactionMenue = 6,
	eManageUsers=7,
	eExit = 8
};
enum enManageUserMenueOption
{
	enListUsers=1,
	enAddNewUser=2,
	enDeleteUser=3,
	enUpdateUser=4,
	enFindUser=5,
	enBack
};
enum enTransactionMenueOptions
{
	eDeposit = 1,
	eWithdraw = 2,
	eShowTotalBalance = 3,
	eShowMainMenue = 4
};
enum enMainMenuePermissions
{
	pFullAccess=-1,
	pListClient=1,
	pAddclient=2,
	pDeleteClient=4,
	pUpdateClient=8,
	pFindClient=16,
	pTransactions=32,
	pManageUsers=64,
};

struct sUser
{
	string UserName = "";
	string Password = "";
	int Permissions = 0;
	bool MarkToDelete = false;
};
struct sClient
{
	string AccountNumber = "";
	string PinCode = "";
	string Name = "";
	string Phone = "";
	double AccountBalance = 0;
	bool MarkToDelete = false;
};
sUser CurrentUser;

void ShowManageUserMenue();
void ShowMainMenue();
void ShowAccessDeniedMessage();
void ShowDepositScreen();
void ShowWithDrawScreen();
void ShowTransactionMenue();
void GoBackToMainMenue();
void Login();
bool CheckAccessPermission(enMainMenuePermissions Permission);
bool FindClientByAccountNumber(string AccountNumber, vector <sClient> vClients, sClient& Client);

vector <string> SplitString(string S1, string Delim)
{
	vector <string> vString;
	int Pos = 0;
	string sWord = "";

	while ((Pos = S1.find(Delim)) != std::string::npos)
	{
		sWord = S1.substr(0, Pos);
		if (sWord != "")
		{
			vString.push_back(sWord);

		}
		S1.erase(0, Pos + Delim.length());
	}
	if (S1 != "")
	{
		vString.push_back(S1);
	}
	return vString;
}

sClient ConvertLineToRecord(string Line, string Delim = "#//#")
{
	sClient Client;
	vector <string> vClientData;
	vClientData = SplitString(Line, Delim);

	Client.AccountNumber = vClientData[0];
	Client.PinCode = vClientData[1];
	Client.Name = vClientData[2];
	Client.Phone = vClientData[3];
	Client.AccountBalance = stod(vClientData[4]);

	return Client;

}

sUser ConvertUserLineToRecord(string Line, string Delim = "#//#")
{
	sUser User;
	vector <string> vUserData;

	vUserData = SplitString(Line, Delim);
	User.UserName = vUserData[0];
	User.Password = vUserData[1];
	User.Permissions = stoi(vUserData[2]);

	return User;

}

string ConvertRecordToLine(sClient Client, string Delim = "#//#")
{
	string stClientRecord = "";
	stClientRecord += Client.AccountNumber + Delim;
	stClientRecord += Client.PinCode + Delim;
	stClientRecord += Client.Name + Delim;
	stClientRecord += Client.Phone + Delim;
	stClientRecord += to_string(Client.AccountBalance);

	return stClientRecord;
}

string ConvertUserRecordToLine(sUser User, string Delim = "#//#")
{
	string sUserRecord = "";
	sUserRecord += User.UserName + Delim;
	sUserRecord += User.Password + Delim;
	sUserRecord += to_string(User.Permissions);

	return sUserRecord;
}

bool ClientExistsByAccountNumber(string AccountNumber, string FileName)
{
	vector <sClient> vClients;
	fstream MyFile;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		sClient Client;

		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			if (Client.AccountNumber == AccountNumber)
			{
				MyFile.close();
				return true;
			}
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return false;
}

bool UserExistsByUserName(string UserName, string FileName)
{
	fstream MyFile;
	MyFile.open(FileName, ios::in);//read Mode
	if (MyFile.is_open())
	{
		string Line;
		sUser User;
		while (getline(MyFile, Line))
		{
			User = ConvertUserLineToRecord(Line);
			if (User.UserName == UserName)
			{
				MyFile.close();
				return true;
			}
		}
		MyFile.close();
	}
	return false;
}

int ReadPremissionsToSet()
{
	int Permissions = 0;
	char Answer = 'n';

	cout << "\nDo you want to give full access y/n ? ";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		return -1;
	}

	cout << "\nDo you want to give access to :\n";
	cout << "Show clinet list y/n ? ";
	cin >> Answer;

	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMainMenuePermissions::pListClient;
	}

	cout << "Add New Client y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMainMenuePermissions::pAddclient;
	}

	cout << "Delete Client y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMainMenuePermissions::pDeleteClient;
	}
	
	cout << "Update Client y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMainMenuePermissions::pUpdateClient;
	}

	cout << "Find Client y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMainMenuePermissions::pFindClient;
	}

	cout << "Transactions y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMainMenuePermissions::pTransactions;
	}

	cout << "Manage Users y/n ? ";
	cin >> Answer;
	if (Answer == 'y' || Answer == 'Y')
	{
		Permissions += enMainMenuePermissions::pManageUsers;
	}

	return Permissions;
}

sClient ReadNewClient()
{
	sClient Client;

	cout << "Enter Account Number ? ";
	getline(cin >> ws, Client.AccountNumber);

	while (ClientExistsByAccountNumber(Client.AccountNumber, ClientsFileName))
	{
		cout << "Client With This Account Number [" << Client.AccountNumber << "] is Already Exists, Enter Another Account Number ? ";
		getline(cin >> ws, Client.AccountNumber);
	}

	cout << "PIN Code ? ";
	getline(cin, Client.PinCode);

	cout << "User Name ? ";
	getline(cin, Client.Name);

	cout << "User Phone ? ";
	getline(cin, Client.Phone);

	cout << "Account Balance ? ";
	cin >> Client.AccountBalance;

	return Client;
}

sUser ReadNewUser()
{
	sUser User;

	cout << "Enter User Name ? ";
	getline(cin >> ws, User.UserName);

	while (UserExistsByUserName(User.UserName, UsersFileName))
	{
		cout << "\nUser [" << User.UserName << "] Already exists, Enter Another User Name ? ";
		getline(cin >> ws, User.UserName);
	}

	cout << "Enter Password ? ";
	getline(cin, User.Password);

	User.Permissions = ReadPremissionsToSet();

	return User;

}

vector <sClient> LoadClientsDataFromFile(string FileName)
{
	vector <sClient> vClients;

	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line = "";
		sClient Client;

		while (getline(MyFile, Line))
		{
			Client = ConvertLineToRecord(Line);
			vClients.push_back(Client);
		}
		MyFile.close();
	}
	return vClients;
}

vector <sUser> LoadUsersDateFromFile(string FileName)
{
	vector <sUser> vUsers;

	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string Line;
		sUser User;

		while (getline(MyFile, Line))
		{
			User = ConvertUserLineToRecord(Line);
			vUsers.push_back(User);
		}
		MyFile.close();
	}
	return vUsers;
}

void PrintClientRecordLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintUserRecordLine(sUser User)
{
	cout << "| " << setw(15) << left << User.UserName;
	cout << "| " << setw(10) << left << User.Password;
	cout << "| " << setw(40) << left << User.Permissions;
}

void PrintClientRecordBalanceLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void ShowAllClientsScreen()
{
	if (!CheckAccessPermission(enMainMenuePermissions::pListClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
	cout << "| " << left << setw(15) << "Accout Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";
	cout <<"\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	if (vClients.size() == 0)
	{
		cout << "No Clients Available in the system !!!";
	}
	else
	{
		for (sClient& C : vClients)
		{
			PrintClientRecordLine(C);
			cout << endl;
		}
	}
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;
}

void PrintClientCard(sClient Client)
{
	cout << "\nThe following are the client details:\n";
	cout << "-----------------------------------";

	cout << "\nAccout Number : " << Client.AccountNumber;
	cout << "\nPin Code : " << Client.PinCode;
	cout << "\nUser Name : " << Client.Name;
	cout << "\nUser Phone : " << Client.Phone;
	cout << "\nAccount Balance : " << Client.AccountBalance;

	cout << "\n-----------------------------------\n";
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

bool FindUserByUserNameAndPassword(string UserName, string Password, sUser& User)
{
	vector <sUser> vUsers = LoadUsersDateFromFile(UsersFileName);

	for (sUser& U : vUsers)
	{
		if (U.UserName == UserName && U.Password == Password)
		{
			User = U;
			return true;
		}
	}
	return false;
}

sClient ChangeClientRecord(string AccountNumber)
{
	sClient Client;

	Client.AccountNumber = AccountNumber;

	cout << "PIN Code ? ";
	getline(cin >> ws, Client.PinCode);

	cout << "User Name ? ";
	getline(cin, Client.Name);

	cout << "User Phone ? ";
	getline(cin, Client.Phone);

	cout << "Account Balance ? ";
	cin >> Client.AccountBalance;

	return Client;
}

sUser ChangeUserRecord(string UserName)
{
	sUser User;

	User.UserName = UserName;

	cout << "Enter Password ? ";
	getline(cin >> ws, User.Password);

	User.Permissions = ReadPremissionsToSet();

	return User;
}

bool MarkClientToDeleteByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	for (sClient& C : vClients)
	{
		if (C.AccountNumber == AccountNumber)
		{
			C.MarkToDelete = true;
			return true;
		}
	}
	return false;
}

bool MarkUserToDeleteByUserName(string UserName, vector <sUser>& vUsers)
{
	for (sUser& U : vUsers)
	{
		if (U.UserName == UserName)
		{
			U.MarkToDelete = true;
			return true;
		}
	}
	return false;
}

vector <sClient> SaveClientsDataToFile(string FileName, vector <sClient> vClients)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	string DataLine;

	if (MyFile.is_open())
	{
		for (sClient& C : vClients)
		{
			if (C.MarkToDelete == false)
			{
				DataLine = ConvertRecordToLine(C);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vClients;
}

vector <sUser> SaveUsersDataToFile(string FileName, vector <sUser> vUsers)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out);

	string DataLine;
	if (MyFile.is_open())
	{
		for (sUser& U : vUsers)
		{
			if (U.MarkToDelete == false)
			{
				DataLine = ConvertUserRecordToLine(U);
				MyFile << DataLine << endl;
			}
		}
		MyFile.close();
	}
	return vUsers;
}

bool DeleteClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);

		cout << "\nAre You Sure You Want to Delete This Client Y/N ? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			MarkClientToDeleteByAccountNumber(AccountNumber, vClients);
			SaveClientsDataToFile(ClientsFileName, vClients);

			vClients = LoadClientsDataFromFile(ClientsFileName);

			cout << "\nClient Deleted Successflly.\n";
			return true;
		}
		return false;
	}
	else
	{
		cout << "\nClient With This Account Number [" << AccountNumber << "] is Not Found, Try Again.\n";
		return false;
	}
	return false;

}

void PrintUserCard(sUser User)
{
	cout << "\nThe following are the User details:\n";
	cout << "-----------------------------------";

	cout << "\nUser Name   : " << User.UserName;
	cout << "\nPassword    : " << User.Password;
	cout << "\nPermissions : " << User.Permissions;
	cout << "\n-----------------------------------\n";
}

bool FindUserByUserName(string Username, vector <sUser> vUsers,sUser& User)
{
	for (sUser& U : vUsers)
	{
		if (U.UserName == Username)
		{
			User = U;
			return true;
		}
	}
	return false;
}

bool DeleteUserByUserName(string UserName, vector <sUser>& vUsers)
{

	if (UserName == "Admin")
	{
		cout << "\nYou Can not Delete This User.";
		return false;
	}

	sUser User;
	char Answer = 'n';

	if (FindUserByUserName(UserName, vUsers, User))
	{
		PrintUserCard(User);

		cout << "\n\nAre You Sure You Want to Delete This User Y/N ? ";
		cin >> Answer;

		if (Answer == 'y' || Answer == 'Y')
		{
			MarkUserToDeleteByUserName(UserName, vUsers);
			SaveUsersDataToFile(UsersFileName, vUsers);

			vUsers = LoadUsersDateFromFile(UsersFileName);

			cout << "\User Deleted Successflly.\n";
			return true;
		}
		return false;
	}
	else
	{
		cout << "\User With This [" <<UserName << "] is Not Found, Try Again.\n";
		return false;
	}

	return false;
	
}

void AddDataLineToFile(string FileName, string stDataLine)
{
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	if (MyFile.is_open())
	{
		MyFile << stDataLine << endl;
		MyFile.close();
	}
}

void AddNewClient()
{
	sClient Client;
	Client = ReadNewClient();

	AddDataLineToFile(ClientsFileName, ConvertRecordToLine(Client));

}

void AddNewClients()
{
	char AddMore = 'Y';
	do
	{
		cout << endl;
		AddNewClient();

		cout << "\n\nClient Added Successfully,\nDo You Want To Add More Clients Y/N ? ";
		cin >> AddMore;

		if (toupper(AddMore) == 'Y')
		{
			system("cls"); 

			
			cout << "\n------------------------------------------\n";
			cout << "\t Add New Client Screen ";
			cout << "\n------------------------------------------\n";
		}

	} while (toupper(AddMore) == 'Y');
}

void AddNewUser()
{
	sUser User;
	User = ReadNewUser();
	AddDataLineToFile(UsersFileName, ConvertUserRecordToLine(User));
}

void AddNewUsers()
{
	char AddMore = 'Y';
	do
	{
		cout << endl;
		AddNewUser();

		cout << "\n\User Added Successfully,\nDo You Want To Add More Users Y/N ? ";
		cin >> AddMore;

		if (toupper(AddMore) == 'Y')
		{
			system("cls");


			cout << "\n------------------------------------------\n";
			cout << "\t Add New User Screen ";
			cout << "\n------------------------------------------\n";
		}

	} while (toupper(AddMore) == 'Y');
}

bool UpdateClientByAccountNumber(string AccountNumber, vector <sClient>& vClients)
{
	sClient Client;
	char Answer = 'n';

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);

		cout << "\nAre You Sure you want to update this Client Data Y/N ?";
		cin >> Answer;
		cout << endl;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (sClient& C : vClients)
			{
				if (C.AccountNumber == AccountNumber)
				{
					C = ChangeClientRecord(AccountNumber);
					break;
				}
			}
			SaveClientsDataToFile(ClientsFileName, vClients);

			cout << "\nClient Updated Successflly.\n";
			return true;
		}

	}
	else
	{
		cout << "\nClient With This Account Number [" << AccountNumber << "] is not Found, Try Again.\n";
		return false;
	}

}

bool UpdateUserByUserName(string UserName, vector <sUser>& vUsers)
{
	sUser User;
	char Answer = 'n';

	if (FindUserByUserName(UserName, vUsers, User))
	{
		PrintUserCard(User);

		cout << "\nAre You Sure you want to update this User Data Y/N ?";
		cin >> Answer;
		cout << endl;
		if (Answer == 'y' || Answer == 'Y')
		{
			for (sUser& U : vUsers)
			{
				if (U.UserName ==UserName)
				{
					U = ChangeUserRecord(UserName);
					break;
				}
			}
			SaveUsersDataToFile(UsersFileName, vUsers);

			cout << "\User Updated Successflly.\n";
			return true;
		}

	}
	else
	{
		cout << "\User With This User Name [" << UserName << "] is not Found, Try Again.\n";
		return false;
	}

}

void GoBackToTransactionScreen()
{
	cout << "\nPress Any Key to go back to Transaction Menue...";
	system("pause>0");
	ShowTransactionMenue();
}

bool DepositBalanceToClientByAccountNumber(string AccountNumber, double Amount, vector <sClient>& vClients)
{
	char Answer = 'n';

	cout << "\nAre you sure you want to perform this transaction ? Y/N ? ";
	cin >> Answer;

	if (Answer == 'Y' || Answer == 'y')
	{
		for (sClient& C : vClients)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C.AccountBalance += Amount;
				SaveClientsDataToFile(ClientsFileName, vClients);
				cout << "\n\nDone Successflly. New Amount is :" << C.AccountBalance;

				return true;
			}
		}
	}
	return false;
}

string ReadClientAccountNumber()
{
	string AccountNumber = "";
	cout << "Please Enter Account Number ? ";
	cin >> AccountNumber;

	return AccountNumber;
}

void ShowDeleteClientScreen()
{
	cout << "\n------------------------------------------\n";
	cout << "\t Delete Client Screen ";
	cout << "\n------------------------------------------\n";

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	DeleteClientByAccountNumber(AccountNumber, vClients);
}

string ReadUserName()
{
	string UserName;
	cout << "Please Enter User Name ? ";
	getline(cin >> ws, UserName);
	return UserName;
}

void ShowDeleteUserScreen()
{
	if (!CheckAccessPermission(enMainMenuePermissions::pDeleteClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n------------------------------------------\n";
	cout << "\t Delete User Screen ";
	cout << "\n------------------------------------------\n";

	vector <sUser> vUsers = LoadUsersDateFromFile(UsersFileName);
	string UserName = ReadUserName();
	DeleteUserByUserName(UserName, vUsers);
}

void ShowUpdateClientScreen()
{
	if (!CheckAccessPermission(enMainMenuePermissions::pUpdateClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n------------------------------------------\n";
	cout << "\t Update Client Info Screen ";
	cout << "\n------------------------------------------\n";

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowUpdateUserScreen()
{
	cout << "\n------------------------------------------\n";
	cout << "\t Update User Info Screen ";
	cout << "\n------------------------------------------\n";

	vector <sUser> vUsers = LoadUsersDateFromFile(UsersFileName);
	string UserName = ReadUserName();
	UpdateUserByUserName(UserName, vUsers);
}

void ShowAddNewClientsScreen()
{
	if (!CheckAccessPermission(enMainMenuePermissions::pAddclient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	system("cls");
	cout << "\n------------------------------------------\n";
	cout << "\t Add New Client Screen ";
	cout << "\n------------------------------------------\n";

	AddNewClients();
}

void ShowFindClientScreen()
{
	if (!CheckAccessPermission(enMainMenuePermissions::pFindClient))
	{
		ShowAccessDeniedMessage();
		return;
	}

	cout << "\n------------------------------------------\n";
	cout << "\t Find Client Screen ";
	cout << "\n------------------------------------------\n";

	sClient Client;
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();

	if (FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		PrintClientCard(Client);
	}
	else
	{
		cout << "Client With This Account Number [" << AccountNumber << "] is Not Found, Try Again.\n";
	}

}

void ShowFindUserScreen()
{
	cout << "\n------------------------------------------\n";
	cout << "\t Find User Screen ";
	cout << "\n------------------------------------------\n";

	sUser User;
	vector <sUser> vUsers = LoadUsersDateFromFile(UsersFileName);
	string UserName = ReadUserName();

	if (FindUserByUserName(UserName, vUsers, User))
	{
		PrintUserCard(User);
	}
	else
	{
		cout << "User With This User Name [" << UserName << "] is Not Found, Try Again.\n";
	}

}

void ShowExitScreen()
{
	cout << "\n------------------------------------------\n";
	cout << "\t Program Ends :) ";
	cout << "\n------------------------------------------\n";

}

void ShowTotalBalances()
{
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);

	cout << "\n\t\t\t\t\tClient List (" << vClients.size() << ") Client(s).";
	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Account Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Account Balance";

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	double TotalBalances = 0;

	if (vClients.size() == 0)
	{
		cout << "\t\t\t\nNo Clients Available in the system.\n";

	}
	else
	{
		for (sClient& C : vClients)
		{
			PrintClientRecordBalanceLine(C);
			TotalBalances += C.AccountBalance;
			cout << endl;
		}
	}

	cout << "\n_______________________________________________________";
	cout << "_________________________________________\n" << endl;

	cout << "\t\t\t\t\t  Total Balances : " << TotalBalances;

}

void ShowTotalBalancesScreen()
{
	ShowTotalBalances();
}

short ReadTransactionMenueOption()
{
	short Option = 0;
	cout << "Choose From [1 to 4] ? ";
	cin >> Option;
	return Option;
}

void PerfromTransactionMenuOption(enTransactionMenueOptions TransactionMenueOption)
{
	switch (TransactionMenueOption)
	{
	case enTransactionMenueOptions::eDeposit:
	{
		system("cls");
		ShowDepositScreen();
		GoBackToTransactionScreen();
		break;
	}
	case enTransactionMenueOptions::eWithdraw:
	{
		system("cls");
		ShowWithDrawScreen();
		GoBackToTransactionScreen();
		break;
	}
	case enTransactionMenueOptions::eShowTotalBalance:
	{
		system("cls");
		ShowTotalBalancesScreen();
		GoBackToTransactionScreen();
		break;
	}
	case enTransactionMenueOptions::eShowMainMenue:
	{
		system("cls");
		ShowMainMenue();
		break;
	}
	}
}

void ShowAccessDeniedMessage()
{
	cout << "-------------------------------------------\n";
	cout << "Access Denied,\nyou Don't Have Permission To Do This,\nPlease Contact Your Admin.\n";
	cout << "-------------------------------------------\n";
}

void ShowTransactionMenue()
{
	if (!CheckAccessPermission(enMainMenuePermissions::pTransactions))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenue();
		return;
	}

	system("cls");
	cout << "============================================\n";
	cout << "\t\tTransaction Main Menue \n";
	cout << "============================================\n";
	cout << "\t[1] Deposit.\n";
	cout << "\t[2] WithDraw.\n";
	cout << "\t[3] Show Total Balance.\n";
	cout << "\t[4] Main Menue.\n";
	cout << "============================================\n";

	PerfromTransactionMenuOption((enTransactionMenueOptions)ReadTransactionMenueOption());
}

void GoBackToMainMenue()
{
	cout << "\nPress Any Key to go back to Main Menue...";
	system("pause>0");
	ShowMainMenue();
}

short ReadMainMenueOption()
{
	short Choise = 0;
	cout << "Choose From [1 to 8] ? ";
	cin >> Choise;

	return Choise;
}

short ReadManageUserMenueOption()
{
	short Choise = 0;
	cout << "Choose From [1 to 6] ? ";
	cin >> Choise;

	return Choise;
}

void PerformMainMenueOption(enMainMenueOptions MainMenueOption)
{
	switch (MainMenueOption)
	{
	case enMainMenueOptions::eListClients:

		system("cls");
		ShowAllClientsScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eAddNewClient:

		system("cls");
		ShowAddNewClientsScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eDeleteClient:

		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eUpdateClient:

		system("cls");
		ShowUpdateClientScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eFindClient:

		system("cls");
		ShowFindClientScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOptions::eShowtransactionMenue:
		system("cls");
		ShowTransactionMenue();
		break;

	case enMainMenueOptions::eManageUsers:
		system("cls");
		ShowManageUserMenue();
		break;

	case enMainMenueOptions::eExit:

		system("cls");
		//ShowExitScreen();
		Login();
		break;

	}
}

void ShowDepositScreen()
{
	cout << "-----------------------------------\n";
	cout << "\tDeposit Screen\n";
	cout << "-----------------------------------\n";

	sClient Client;
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient With This Account Number [" << AccountNumber << "] is Not Found, Try Again.";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClientCard(Client);

	double Amount = 0;
	cout << "Please Enter Deposit Amount : ";
	cin >> Amount;

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount, vClients);

}

void ShowWithDrawScreen()
{
	cout << "-----------------------------------\n";
	cout << "\tWithDraw Screen\n";
	cout << "-----------------------------------\n";

	sClient Client;
	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();

	while (!FindClientByAccountNumber(AccountNumber, vClients, Client))
	{
		cout << "\nClient With This Account Number [" << AccountNumber << "] is not Found, Try Again.\n";
		AccountNumber = ReadClientAccountNumber();
	}

	PrintClientCard(Client);

	double Amount = 0;
	cout << "\nPlease Enter WithDraw Amount ? ";
	cin >> Amount;

	while (Amount > Client.AccountBalance)
	{
		cout << "Amount Exceeds The Balance, You Can WithDraw up to : " << Client.AccountBalance << "\nPlease Try Again :\nPlease Enter WithDraw Amount ? ";
		cin >> Amount;
	} 

	DepositBalanceToClientByAccountNumber(AccountNumber, Amount * -1, vClients);
}

void ShowAllUsersScreen()
{
	vector <sUser> vUsers = LoadUsersDateFromFile(UsersFileName);

	cout << "\n\t\t\t\t\t Users List (" << vUsers.size() << ") User(s).";
	cout << "\n-----------------------------------------------------------";
	cout << "-----------------------------------\n\n";

	cout << "| " << left << setw(15) << "User Name";
	cout << "| " << left << setw(10) << "Password";
	cout << "| " << left << setw(40) << "Permissions";

	cout << "\n-----------------------------------------------------------";
	cout << "-----------------------------------\n\n";

	if (vUsers.size() == 0)
		cout << "\t\t\t\tNo Users Available in the system";
	else

		for (sUser& User : vUsers)
		{
			PrintUserRecordLine(User);
			cout << endl;
		}
	cout << "\n-----------------------------------------------------------";
	cout << "-----------------------------------\n\n";
}

void ShowListUsersScreen()
{
	ShowAllUsersScreen();
}

void GoBackToManageUsersMenue()
{
	cout << "\nPress Any Key to go back to Main Menue...";
	system("pause>0");
	ShowManageUserMenue();
}

bool CheckAccessPermission(enMainMenuePermissions Permission)
{
	if (CurrentUser.Permissions == enMainMenuePermissions::pFullAccess)
		return true;
	if ((Permission & CurrentUser.Permissions) == Permission)
		return true;
	else
		return false;
}

void ShowAddNewUserScreen()
{
	cout << "----------------------------------\n";
	cout << "\tAdd New User Screen";
	cout << "\n----------------------------------\n";

	AddNewUsers();
}

void PerformManageUserMenueOption(enManageUserMenueOption ManageUserOption)
{
	switch (ManageUserOption)
	{
	case enManageUserMenueOption::enListUsers:
	{
		system("cls");
		ShowListUsersScreen();
		GoBackToManageUsersMenue();
		break;
	}

	case enManageUserMenueOption::enAddNewUser:
	{
		system("cls");
		ShowAddNewUserScreen();
		GoBackToManageUsersMenue();
		break;
	}
	case enManageUserMenueOption::enDeleteUser:
	{
		system("cls");
		ShowDeleteUserScreen();
		GoBackToManageUsersMenue();
		break;
	}

	case enManageUserMenueOption::enUpdateUser:
	{
		system("cls");
		ShowUpdateUserScreen();
		GoBackToManageUsersMenue();
		break;
	}
	case enManageUserMenueOption::enFindUser:
	{
		system("cls");
		ShowFindUserScreen();
		GoBackToManageUsersMenue();
		break;
	}

	case enManageUserMenueOption::enBack:
	{
		system("cls");
		ShowMainMenue();
	}
	}
}

void ShowManageUserMenue()
{
	if (!CheckAccessPermission(enMainMenuePermissions::pManageUsers))
	{
		ShowAccessDeniedMessage();
		GoBackToMainMenue();
		return;
	}

	system("cls");
	cout << "============================================\n";
	cout << "\tManage User Menue Screen\n";
	cout << "============================================\n";
	cout << "\t[1] List Users.\n";
	cout << "\t[2] Add New User.\n";
	cout << "\t[3] Delete User.\n";
	cout << "\t[4] Update User.\n";
	cout << "\t[5] Find User.\n";
	cout << "\t[6] Main Menue.\n";
	cout << "============================================\n";
	
	PerformManageUserMenueOption((enManageUserMenueOption)ReadManageUserMenueOption());

}

void ShowMainMenue()
{
	system("cls");
	cout << "===========================================\n";
	cout << "\t\tMain Menue Screen\n";
	cout << "===========================================\n";
	cout << "\t[1] Show Client List.\n";
	cout << "\t[2] Add New Client.\n";
	cout << "\t[3] Delete Client.\n";
	cout << "\t[4] Update Client Info.\n";
	cout << "\t[5] Find Client.\n";
	cout << "\t[6] Transactions. \n";
	cout << "\t[7] Manage Users. \n";
	cout << "\t[8] Logout.\n";
	cout << "===========================================\n";

	PerformMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}

bool LoadUserInfo(string Username, string Password)
{
	if (FindUserByUserNameAndPassword(Username, Password, CurrentUser))
		return true;
	else
		return false;
}

void Login()
{
	bool LoginFaild = false;
	string Username, Password;
	do
	{
		system("cls");
		cout << "-------------------------------\n";
		cout << "\tLogin Screen";
		cout << "\n-------------------------------\n";

		if (LoginFaild)
		{
			cout << "Invalid UserName OR Password !!\n";
		}
		cout << "Enter User Name ? ";
		getline(cin >> ws, Username);

		cout << "Enter User Password ? ";
		cin >> Password;

		LoginFaild = !LoadUserInfo(Username, Password);

	} while (LoginFaild);

	ShowMainMenue();
}

int main()
{
	Login();
	system("pause>0");
	return 0;
}

