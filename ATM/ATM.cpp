
#include <iostream>
#include <string>
#include<vector>
#include <fstream>
#include <iomanip>

using namespace std;

const string FileName = "FileClient.txt";
enum Choice { QuickWithdrew = 1, NormalWithdrew,Deposit,CheckBalance,Logout};
struct st_client_data
{
    string acount_number;
    string pin_code;
    string name;
    string phone;
    double account_balance;
    bool make_delete = false;
};
st_client_data GlobalClientData;
short read_num_from_to(short from, short to, string m= "Choose what do you want to do?")
{
    short n;
    do
    {
        cout << m<<" [" << from << " to " << to<<" ] ? ";
        cin >> n;
    } while (n < from || n>to);
    return n;
}
st_client_data ReadLoginData()
{
    st_client_data  LoginData;
    string AccountNum;
    string PIN;
    cout << "Enter Account Number? ";
    cin >> LoginData.acount_number ;
    cout << "Enter PIN? ";
    cin >> LoginData.pin_code;
    return LoginData;
}
vector <string > split_string(string s, string delim = " ")
{
    vector <string >v_words;
    string sword;
    short pos = 0;
    while ((pos = s.find(delim)) != string::npos)
    {
        sword = s.substr(0, pos);
        if (sword != "")
        {
            v_words.push_back(sword);
        }
        s.erase(0, pos + delim.length());
    }
    if (s != "")
    {
        v_words.push_back(s);
    }

    return v_words;
}
st_client_data convert_line_to_record(string line, string delim = "#//#")
{
    vector <string >v_data;
    v_data = split_string(line, delim);

    st_client_data client_data;

    client_data.acount_number = v_data[0];
    client_data.pin_code = v_data[1];
    client_data.name = v_data[2];
    client_data.phone = v_data[3];
    client_data.account_balance = stod(v_data[4]);

    return client_data;
}
vector <string > get_lines_from_file(string FileName)
{
    vector <string >v_lines;
    fstream FileClient;
    FileClient.open(FileName, ios::in);
    string line;
    if (FileClient.is_open())
    {
        while (getline(FileClient, line))
        {
            v_lines.push_back(line);
        }

        FileClient.close();
    }
    return v_lines;
}
vector< st_client_data> get_clients_data()
{
    vector< st_client_data>v_client_records;

    vector <string >v_lines;
    v_lines = get_lines_from_file(FileName);

    st_client_data client_data;
    for (string& line : v_lines)
    {
        client_data = (convert_line_to_record(line));
        v_client_records.push_back(client_data);
    }
    return v_client_records;
}
bool is_found_client_by_account_number_and_PIN(vector< st_client_data>& v_client_records, st_client_data& client_data)
{

    for (st_client_data& client_record : v_client_records)
    {
        if (client_record.acount_number  == client_data .acount_number  && client_record.pin_code== client_data.pin_code )
        {
            client_data = client_record;
            return true;
        }
    }
    return false;
}
string convert_record_to_line(st_client_data client_data, string delim = "#//#")
{
    string line = "";
    line += client_data.acount_number + delim;
    line += client_data.pin_code + delim;
    line += client_data.name + delim;
    line += client_data.phone + delim;
    line += to_string(client_data.account_balance);

    return line;
}
void save_vector_to_file_by_mark_delete(vector< st_client_data>& v_client_records, string FileName)
{

    fstream FileClient;

    FileClient.open(FileName, ios::out);
    string line;
    if (FileClient.is_open())
    {
        for (st_client_data& c : v_client_records)
        {
            if (!c.make_delete)
            {
                line = convert_record_to_line(c);
                FileClient << line << endl;
            }
        }


        FileClient.close();
    }
}
void deposit_or_withdraw_by_acount_number(vector< st_client_data>& v_client_records, string account_number, double amoung, bool is_withdraw = false)
{
    for (st_client_data& client_data : v_client_records)
    {
        if (client_data.acount_number == account_number)
        {
            if (is_withdraw)
                client_data.account_balance -= amoung;
            else
                client_data.account_balance += amoung;
            save_vector_to_file_by_mark_delete(v_client_records, FileName);
            cout << "<\n\nDone successfully,New balance is : " << client_data.account_balance;
            break;
        }
    }

}
bool ask(string m)
{
    char is_remove;
    cout << "\n\n" << m;
    cin >> is_remove;

    is_remove = tolower(is_remove);

    if (is_remove == 'y')
        return true;
    else
        return false;
}
short ReturnAmoungWithdrew(short Num)
{
    short arr[] = { 20,50,100,200,400,600,800,1000 };
   return arr[Num - 1];
}
void QuickWithdrewMenu()
{
    system("cls");
    cout << "========================================\n";
    cout << "              Quick Withdrew                \n";
    cout << "========================================\n";
    cout << "\t[1] 20\t\t[2] 50\n";
    cout << "\t[3] 100\t\t[4] 200\n";
    cout << "\t[5] 400\t\t[6] 600\n";
    cout << "\t[7] 800\t\t[8] 1000\n";
    cout << "\t[9] Exit\n";
    cout << "========================================\n";

}
bool CheckAmoungWithdrewLarge(int amoung)
{
    if (amoung > GlobalClientData.account_balance)
    {
        cout << "\nThe Amount exceeds your balance, Make another choice.\n";
        system("pause");
        return true;
    }
    return false;
}
void PerformQuickWithdrew()
{
    vector< st_client_data> v_client_records = get_clients_data();
    bool IsLarge;
    short WhatWithDrew;
    short amoung;
    do
    {
        QuickWithdrewMenu();
        cout << "Your Withdrew is : " << GlobalClientData.account_balance << endl;


        cout << "Choose What to do from [1] to [9] ? ";
        cin >> WhatWithDrew;

        if (!(WhatWithDrew > 8 || WhatWithDrew < 1))
            amoung = ReturnAmoungWithdrew(WhatWithDrew);
        else
            return;

        IsLarge = CheckAmoungWithdrewLarge(amoung);
    } while (IsLarge);

    if (ask("Are you sure You want perform this transaction? y/n ? "))
    {
        deposit_or_withdraw_by_acount_number(v_client_records, GlobalClientData.acount_number, amoung, true);
        GlobalClientData.account_balance -= amoung;
    }
}
void NormalWithdrewScreen()
{
    system("cls");
    cout << "----------------------------------------\n";
    cout << "          Normal Withdrew Screen        \n";
    cout << "----------------------------------------\n";
}
void PerformNormalWithdrew()
{
    vector< st_client_data> v_client_records = get_clients_data();
    int AmoungWithdrew;
    bool IsLarge;
    do
    {
        NormalWithdrewScreen();
        do
        {
            cout << "\nEnter an amount multiple of 5's ? ";
            cin >> AmoungWithdrew;
        } while ((AmoungWithdrew % 5 != 0)|| AmoungWithdrew<0);
        IsLarge = CheckAmoungWithdrewLarge(AmoungWithdrew);
    } while (IsLarge);

    if (ask("Are you sure You want perform this transaction? y/n ? "))
    {
        deposit_or_withdraw_by_acount_number(v_client_records, GlobalClientData.acount_number, AmoungWithdrew, true);
        GlobalClientData.account_balance -= AmoungWithdrew;
    }

}
void PerformDeposit()
{
    vector< st_client_data> v_client_records = get_clients_data();
    system("cls");
    cout << "----------------------------------------\n";
    cout << "             Deposit Screen        \n";
    cout << "----------------------------------------\n";
    double Amount;
    do
    {
        cout << "\nEnter a positive Deposit Amount? ";
        cin >> Amount;
    } while (Amount <= 0);
    if (ask("Are you sure You want perform this transaction? y/n ? "))
    {
        deposit_or_withdraw_by_acount_number(v_client_records, GlobalClientData.acount_number, Amount);
        GlobalClientData.account_balance += Amount;
    }
}
void CheckBalanceScreen()
{
    system("cls");
    cout << "----------------------------------------\n";
    cout << "         Check Balance Screen \n";
    cout << "----------------------------------------\n";
    cout << "Your Balance is : " << GlobalClientData.account_balance;
}
void ShowLoginScreen()
{
	system("cls");
	cout << "----------------------------------------\n";
	cout << "           Login Screen \n";
	cout << "----------------------------------------\n";
}
void Login();
void GoBackToMainMenu();
void PerformMainMenu(short num)
{
    switch (num)
    {
    case Choice::QuickWithdrew:
        PerformQuickWithdrew();
        GoBackToMainMenu();
        break;
    case Choice::NormalWithdrew :
        PerformNormalWithdrew();
        GoBackToMainMenu();
        break;
    case Choice::Deposit :
        PerformDeposit();
        GoBackToMainMenu();
        break;
    case Choice::CheckBalance :
        CheckBalanceScreen();
        GoBackToMainMenu();
        break;
    case Choice::Logout:
        Login();
        break;
    }
}
void show_main_menu()
{
    system("cls");
    cout << "=============================================\n";
    cout << "              ATM Main Menu screen             \n";
    cout << "=============================================\n";
    cout << "        [1] Quick Withdrew.\n";
    cout << "        [2] Normal Withdrew.\n";
    cout << "        [3] Deposit.\n";
    cout << "        [4] Check Balance.\n";
    cout << "        [5] Logout.\n";
    cout << "=============================================\n";
    PerformMainMenu(read_num_from_to(1, 5));
}
void GoBackToMainMenu()
{
    cout << "\n\n\nPress any key to Go back to main menu...";
    system("pause>0");

    show_main_menu();
}
void Login()
{
    bool IsFound=true;
    vector< st_client_data> v_client_records = get_clients_data();
    st_client_data  LoginData;
    do
    {
        ShowLoginScreen();

        if (!IsFound)
            cout << "Invalid Account Number/PinCode!\n";
        
         LoginData = ReadLoginData();

        IsFound = is_found_client_by_account_number_and_PIN(v_client_records, LoginData);
    } while (!IsFound);
    GlobalClientData = LoginData;
    show_main_menu();
}
int main()
{
    Login();
	return 0;
}