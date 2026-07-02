#include<iostream>
#include<string>
#include<vector>
#include<iomanip>
#include<cctype>
#include<fstream>

using namespace std;

const string ClientsFileName = "Clients.txt";

enum enMainMenueOptions
{
	eListClients = 1,
	eAddNewClient = 2,
	eDeleteClient = 3,
	eUpdateClient = 4,
	eFindClient = 5,
	eShowtransactionMenue = 6,
	eExit = 7
};

enum enTransactionMenueOptions
{
	eDeposit = 1,
	eWithdraw = 2,
	eShowTotalBalance = 3,
	eShowMainMenue = 4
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

void ShowMainMenue();

void ShowDepositScreen();

void ShowWithDrawScreen();

void ShowTransactionMenue();

void GoBackToMainMenue();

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

void PrintClientRecordLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(10) << left << Client.PinCode;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.Phone;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void PrintClientRecordBalanceLine(sClient Client)
{
	cout << "| " << setw(15) << left << Client.AccountNumber;
	cout << "| " << setw(40) << left << Client.Name;
	cout << "| " << setw(12) << left << Client.AccountBalance;
}

void ShowAllClientsScreen()
{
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

void ShowUpdateClientScreen()
{
	cout << "\n------------------------------------------\n";
	cout << "\t Update Client Info Screen ";
	cout << "\n------------------------------------------\n";

	vector <sClient> vClients = LoadClientsDataFromFile(ClientsFileName);
	string AccountNumber = ReadClientAccountNumber();
	UpdateClientByAccountNumber(AccountNumber, vClients);
}

void ShowAddNewClientsScreen()
{
	system("cls");
	cout << "\n------------------------------------------\n";
	cout << "\t Add New Client Screen ";
	cout << "\n------------------------------------------\n";

	AddNewClients();
}

void ShowFindClientScreen()
{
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

void ShowTransactionMenue()
{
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
	cout << "Choose From [1 to 7] ? ";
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

	case enMainMenueOptions::eExit:

		system("cls");
		ShowExitScreen();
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
	cout << "\t[7] Exit.\n";
	cout << "===========================================\n";

	PerformMainMenueOption((enMainMenueOptions)ReadMainMenueOption());
}

int main()
{
	ShowMainMenue();
	system("pause>0");
	return 0;
}