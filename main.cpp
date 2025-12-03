#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct User
{
    string username;
    string password;
    int balance;
};

vector<User> users;
int userIndex;

void loadUsers(){
    ifstream db("users.txt");
    
    string u, p;
    int b;
    
    while(db >> u >> p >> b){
        users.push_back({u,p,b});
    }
    db.close();
}

void saveUsers(){
    ofstream db("users.txt");
    for (int i = 0; i < users.size(); i++)
    {
        db << users[i].username << " " << users[i].password << " " << users[i].balance << endl; 
    }
    
    db.close();
}

bool isAvailable(string username){
    for(int i = 0; i < users.size(); i++){
        if (username == users[i].username)
        {
            return true;
        }
    }
    return false;
}

void addBalance(string username, int value){
    for (int i = 0; i < users.size(); i++)
    {
        if (username == users[i].username)
        {
            users[i].balance += value;
        }
    }
}

void substractBalance(string username, int value){
    for (int i = 0; i < users.size(); i++)
    {
        if (username == users[i].username)
        {
            users[i].balance -= value;
        }
    }
}

void deposit(){
    cout << "----------------------------------\n";
    cout << "            Deposit\n";
    cout << "----------------------------------\n";
    int value;
    cout << "masukan jumlah : ";
    cin >> value;
    addBalance(users[userIndex].username, value);
    saveUsers();
    cout << "-------------Berhasil--------------\n";
    system("pause");
}

void withdraw(){
    cout << "----------------------------------\n";
    cout << "            Withdraw\n";
    cout << "----------------------------------\n";
    int value;
    cout << "masukan jumlah : ";
    cin >> value;
    if (value <= users[userIndex].balance)
    {
        substractBalance(users[userIndex].username, value);
        saveUsers();
        cout << "-------------Berhasil--------------\n";
        system("pause");
    }else{
        cout << "saldo anda tidak cukup wak!\n";
        system("pause");
    }
    
}

void transfer(){
    string receiver;
    int value;
    cout << "----------------------------------\n";
    cout << "           Transfer\n";
    cout << "----------------------------------\n";
    
    cout << "Masukan username penerima : ";
    cin >> receiver;
    
    if (isAvailable(receiver))
    {
        cout << "Masukan jumlah : ";
        cin >> value;
        if(value <= users[userIndex].balance){
            substractBalance(users[userIndex].username, value);
            addBalance(receiver, value);
            saveUsers();
            cout << "-------------Berhasil--------------\n";
            system("pause");
        }else{
            cout << "Saldo anda kurang wok!\n";
            system("pause");
        }
    }else{
        cout << "Username penerima tidak tersedia!\n";
        system("pause");
    }
    
    
}

void userDetail()
{
    cout << "----------------------------------\n";
    cout << "Username :" << users[userIndex].username << endl;
    cout << "Saldo :" << users[userIndex].balance << endl;
    cout << "----------------------------------\n";
}

void menu()
{
    while (true)
    {
        int pilihan;
        userDetail();
        cout << "0. Exit\n1. Deposit\n2. Withdraw\n3. Transfer\n";
        cout << "Pilih (1-3) : ";
        cin >> pilihan;
        
        switch (pilihan)
        {
            case 0:
            return;
            case 1:
            deposit();
            break;
            case 2:
            withdraw();
            break;
            case 3:
            transfer();
            break;
            default:
            cout << "Pilihan tidak valid\n";
            system("pause");
        }
    }
}

void login(){
    string u, p;
    bool isMatches = false;
    cout << "----------------------------------\n";
    cout << "             Login\n";
    cout << "----------------------------------\n";
    cout << "Masukan username : ";
    cin >> u;
    cout << "Masukan password : ";
    cin >> p;
    
    for(int i = 0; i < users.size(); i++){
        if (u == users[i].username && p == users[i].password)
        {
            userIndex = i;
            isMatches = true;
            cout << "-------------Berhasil--------------\n";
            system("pause");
            menu();
            return;
        }
    }
    
    if(!isMatches){
        cout << "Username atau password salah!!\n";
        system("pause");
    }
}

void Register(){
    string u, p;
    cout << "----------------------------------\n";
    cout << "             Register\n";
    cout << "----------------------------------\n";
    cout << "Masukan username : ";
    cin >> u;
    if(!isAvailable(u)){
        cout << "Masukan password : ";
        cin >> p;
        users.push_back({u,p,0});
        saveUsers();
        cout << "-------------Berhasil--------------\n";
        system("pause");
        login();
    }else{
        cout << "Username sudah dipakai!, silahkan ganti\n";
        system("pause");
    }
}

void welcome()
{
    while (true)
    {
        int pilihan;
        cout << "----------------------------------\n";
        cout << "  Selamat Datang di Bank YAGATAW  \n";
        cout << "----------------------------------\n";
        cout << "0. Exit\n1. Login\n2. register\n";
        cout << "pilih (1/2) : ";
        cin >> pilihan;
        switch (pilihan)
        {
        case 0:
            return;
        case 1:
            login();
            break;
        case 2:
            Register();
            break;
        default:
            cout << "Pilihan tidak valid";
        }
    }
}

int main(){
    loadUsers();
    welcome();
    return 0;
}