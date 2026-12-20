#include <iostream>
#include<iomanip>
#include<fstream>
#include<string>
#include<vector>

const std::string clientFileName = "Clients.txt";
const std::string usersFileName = "Users.txt";

enum mainMenueOptions
{
    eShowClientList = 1, eAddNewClient = 2, eDeleteClient = 3, eUpdateClientInfo = 4, eFindClient = 5, eTransactions = 6, eManageUsers = 7, eExit = 8
};

enum transactionMenueOptions
{
    eDeposit = 1, eWithdraw = 2, eTotalBalances = 3, eBackToMainMenue = 4
};

enum manageUsersMenueOptions
{
    eShowUserList = 1, eAddNewUser = 2, eDeleteUser = 3, eUpdateUser = 4, eFindUser = 5, eMainMenue = 6
};

enum mainMenuePermissions
{
    eAllPer = -1, eShowClientListPer = 1, eAddNewClientPer = 2, eDeleteClientPer = 4, eUpdateClientInfoPer = 8, eFindClientPer = 16, eTransactionsPer = 32, eManageUsersPer = 64
};

struct Client
{
    std::string accountNumber;
    std::string pinCode;
    std::string name;
    std::string phoneNumber;
    double accountBalance;
    bool markForDelete = false;
};

struct User
{
    std::string userName;
    std::string password;
    short permissions;
    bool markForDelete = false;
};

void showMainMenueScreen();
void showTransactionsScreen();
void showManageUsersScreen();
bool checkAccessPermission(mainMenuePermissions);
void showAccessDeniedMessage();
void goBackToMainMenue();
void login();

User currentUser;

std::vector<std::string> splitString(std::string s1, std::string delim)
{
    short pos = 0;
    std::string word = "";
    std::vector<std::string> wordList;

    while ((pos = s1.find(delim)) != std::string::npos)
    {
        word = s1.substr(0, pos);
        if (word != "")
            wordList.push_back(word);

        s1.erase(0, pos + delim.length());
    }
    if (s1 != "")
        wordList.push_back(s1);

    return wordList;
}

void addDataLineToFile(std::string fileName, std::string dataLine)
{
    std::fstream myFile;
    myFile.open(fileName, std::ios::out | std::ios::app);

    if (myFile.is_open())
    {
        myFile << dataLine << std::endl;

        myFile.close();
    }

    return;
}


std::string convertRecordeToLine(Client client, std::string seperator = "#//#")
{
    std::string clientRecorde = "";

    clientRecorde += client.accountNumber + seperator;
    clientRecorde += client.pinCode + seperator;
    clientRecorde += client.name + seperator;
    clientRecorde += client.phoneNumber + seperator;
    clientRecorde += std::to_string(client.accountBalance);

    return clientRecorde;
}

Client convertLineToRecord(std::string line, std::string seperator = "#//#")
{
    Client client;
    std::vector<std::string> clientData;

    clientData = splitString(line, seperator);

    client.accountNumber = clientData[0];
    client.pinCode = clientData[1];
    client.name = clientData[2];
    client.phoneNumber = clientData[3];
    client.accountBalance = stod(clientData[4]);

    return client;
}

void printClientCard(Client client)
{
    std::cout << "\nThe following is the extracted client record:\n" << std::endl;
    std::cout << "-------------------------------------\n";
    std::cout << "Account number : " << client.accountNumber << std::endl;
    std::cout << "Pin Code       : " << client.pinCode << std::endl;
    std::cout << "Name           : " << client.name << std::endl;
    std::cout << "Phone Number   : " << client.phoneNumber << std::endl;
    std::cout << "Account Balance: " << client.accountBalance << std::endl;
    std::cout << "-------------------------------------\n";

    return;
}

bool clientExistsByAccountNumber(std::string accountNumber, std::string fileName)
{
   // std::vector<Client> clientList;
    std::fstream myFile;

    myFile.open(fileName, std::ios::in);

    if (myFile.is_open())
    {
        std::string line;
        Client client;

        while (getline(myFile, line))
        {
            client = convertLineToRecord(line);
            if (client.accountNumber == accountNumber)
            {
                myFile.close();
                return true;
            }
            //clientList.push_back(client);
        }

        myFile.close();
    }

    return false;
}

Client readClient()
{
    Client client;

    std::cout << "Enter Account Number: ";
    getline(std::cin >> std::ws, client.accountNumber);

    while (clientExistsByAccountNumber(client.accountNumber, clientFileName))
    {
        std::cout << "Client with (" << client.accountNumber << ") already exist, Enter another Account Number: ";
        getline(std::cin >> std::ws, client.accountNumber);
    }

    std::cout << "Enter PinCode: ";
    getline(std::cin, client.pinCode);

    std::cout << "Enter Name: ";
    getline(std::cin, client.name);

    std::cout << "Enter Phone Number: ";
    getline(std::cin, client.phoneNumber);

    std::cout << "Enter Account Balance: ";
    std::cin >> client.accountBalance;

    return client;
}

void addNewClient()
{
    Client client;
    client = readClient();

    addDataLineToFile(clientFileName, convertRecordeToLine(client));

    return;
}

void addClients()
{
    char addMore = 'Y';

    do
    {
        std::cout << "Adding New Client\n" << std::endl;
        addNewClient();

        std::cout << "\nCleint Added Successfully, do you want to add more clients? [Y/N]: ";
        std::cin >> addMore;
    } while (toupper(addMore) == 'Y');

    return;
}

std::vector<Client> loadClientDataFromFile(std::string fileName)
{
    std::fstream myFile;
    std::vector<Client> clientList;

    myFile.open(fileName, std::ios::in);

    if (myFile.is_open())
    {
        std::string dataLine = "";

        while (getline(myFile, dataLine))
        {
            clientList.push_back(convertLineToRecord(dataLine));
        }

        myFile.close();
    }

    return clientList;
}

void printClientRecord(Client client)
{
    std::cout << "| " << std::setw(15) << std::left << client.accountNumber;
    std::cout << "| " << std::setw(10) << std::left << client.pinCode;
    std::cout << "| " << std::setw(40) << std::left << client.name;
    std::cout << "| " << std::setw(12) << std::left << client.phoneNumber;
    std::cout << "| " << std::setw(12) << std::left << client.accountBalance;

    return;
}

void printAllClientsData(std::vector<Client> clientList)
{
    std::cout << "\n\t\t\t\tClient List (" << clientList.size() << ") Client(s).";
    std::cout << "\n________________________________________________________________________________________________\n" << std::endl;

    std::cout << "| " << std::left << std::setw(15) << "Account Number";
    std::cout << "| " << std::left << std::setw(10) << "Pin Code";
    std::cout << "| " << std::left << std::setw(40) << "Client Name";
    std::cout << "| " << std::left << std::setw(12) << "Phone Number";
    std::cout << "| " << std::left << std::setw(12) << "Balance";

    std::cout << "\n________________________________________________________________________________________________\n" << std::endl;

    for (Client client : clientList)
    {
        printClientRecord(client);
        std::cout << std::endl;
    }
    std::cout << "________________________________________________________________________________________________\n" << std::endl;

    return;
}

std::string readClientAccountNumber()
{
    std::string accountNumber = "";

    std::cout << "\nPlease enter Account Number: ";
    std::cin >> accountNumber;

    return accountNumber;
}

bool findClientByAccountNumber(std::string accountNumber, std::vector<Client> clientList, Client& client)
{
    for (Client& c : clientList)
    {
        if (c.accountNumber == accountNumber)
        {
            client = c;
            return true;
        }
    }

    return false;
}

bool markClientForDeleteByAccountNumber(std::string accountNumber, std::vector<Client>& clientList)
{
    for (Client& client : clientList)
    {
        if (client.accountNumber == accountNumber)
        {
            client.markForDelete = true;
            return true;
        }
    }

    return false;
}

std::vector<Client> saveClientDataToFile(std::string fileName, std::vector<Client> clientList)
{
    std::fstream myFile;
    myFile.open(fileName, std::ios::out);

    if (myFile.is_open())
    {
        std::string dataLine;

        for (Client& client : clientList)
        {
            if (client.markForDelete == false)
            {
                dataLine = convertRecordeToLine(client);
                myFile << dataLine << std::endl;
            }
        }

        myFile.close();
    }

    return clientList;
}

bool deleteClientByAccountNumber(std::string accountNumber, std::vector<Client>& clientList)
{
    Client client;
    char answer = 'n';

    if (findClientByAccountNumber(accountNumber, clientList, client))
    {
        printClientCard(client);

        std::cout << "\n\nAre you sure you want to delete this client? [y/n]: ";
        std::cin >> answer;

        if (answer == 'y' || answer == 'Y')
        {
            markClientForDeleteByAccountNumber(accountNumber, clientList);
            saveClientDataToFile(clientFileName, clientList);

            clientList = loadClientDataFromFile(clientFileName);

            std::cout << "\nClient Deleted Successfully." << std::endl;
            return true;
        }
    }
    else
    {
        std::cout << "\nClient with Account Number (" << accountNumber << ") is Not Found!" << std::endl;
        return false;
    }
}

Client changeClientRecord(std::string accountNumber)
{
    Client client;

    client.accountNumber = accountNumber;

    std::cout << "\nEnter PinCode: ";
    getline(std::cin >> std::ws, client.pinCode);

    std::cout << "Enter Name: ";
    getline(std::cin >> std::ws, client.name);

    std::cout << "Enter Phone Number: ";
    getline(std::cin >> std::ws, client.phoneNumber);

    std::cout << "Enter Account Balance: ";
    std::cin >> client.accountBalance;

    return client;
}

bool updateClientByAccountNumber(std::string accountNumber, std::vector<Client>& clientList)
{
    Client client;
    char answer = 'n';

    if (findClientByAccountNumber(accountNumber, clientList, client))
    {
        printClientCard(client);

        std::cout << "\n\nAre you sure you want to update this client? [y/n]: ";
        std::cin >> answer;

        if (answer == 'y' || answer == 'Y')
        {
            for (Client& c : clientList)
            {
                if (c.accountNumber == accountNumber)
                {
                    c = changeClientRecord(accountNumber);
                    break;
                }
            }
            saveClientDataToFile(clientFileName, clientList);

            std::cout << "\nClient Updated Successfully." << std::endl;
            return true;
        }
    }
    else
    {
        std::cout << "\nClient with Account Number (" << accountNumber << ") is Not Found!" << std::endl;
        return false;
    }
}

void showAllClientListScreen()
{
    if (!checkAccessPermission(mainMenuePermissions::eShowClientListPer))
    {
        showAccessDeniedMessage();
        goBackToMainMenue();
        return;
    }

    std::vector<Client> clientList = loadClientDataFromFile(clientFileName);

    printAllClientsData(clientList);

    return;
}

void showAddNewClientsScreen()
{
    if (!checkAccessPermission(mainMenuePermissions::eAddNewClientPer))
    {
        showAccessDeniedMessage();
        goBackToMainMenue();
        return;
    }

    std::cout << "-------------------------------------\n";
    std::cout << "\tAdd New Clients Screen\n";
    std::cout << "-------------------------------------\n";

    addClients();

    return;
}

void showDeleteClientScreen()
{
    if (!checkAccessPermission(mainMenuePermissions::eDeleteClientPer))
    {
        showAccessDeniedMessage();
        goBackToMainMenue();
        return;
    }

    std::cout << "-------------------------------------\n";
    std::cout << "\tDeleting Client Screen\n";
    std::cout << "-------------------------------------\n";

    std::string accountNumber = readClientAccountNumber();
    std::vector<Client> clientList = loadClientDataFromFile(clientFileName);

    deleteClientByAccountNumber(accountNumber, clientList);

    return;
} 

void showUpdateClientScreen()
{
    if (!checkAccessPermission(mainMenuePermissions::eUpdateClientInfoPer))
    {
        showAccessDeniedMessage();
        goBackToMainMenue();
        return;
    }

    std::cout << "-------------------------------------\n";
    std::cout << "\tUpdate Client Screen\n";
    std::cout << "-------------------------------------\n";

    std::string accountNumber = readClientAccountNumber();
    std::vector<Client> clientList = loadClientDataFromFile(clientFileName);

    updateClientByAccountNumber(accountNumber,clientList);

    return;
}

void showFindClientScreen()
{
    if (!checkAccessPermission(mainMenuePermissions::eFindClientPer))
    {
        showAccessDeniedMessage();
        goBackToMainMenue();
        return;
    }

    std::cout << "-------------------------------------\n";
    std::cout << "\tFind Client Screen\n";
    std::cout << "-------------------------------------\n";

    std::string accountNumber = readClientAccountNumber();
    std::vector<Client> clientList = loadClientDataFromFile(clientFileName);
    Client client;

    if (findClientByAccountNumber(accountNumber, clientList, client))
        printClientCard(client);
    else
        std::cout << "\nClient with Account Number(" << accountNumber << ") is Not found!" << std::endl;

    return;
}

void showEndScreen()
{
    std::cout << "-------------------------------------\n";
    std::cout << "\tLogin Screen\n";
    std::cout << "-------------------------------------\n";

    return;
}

void goBackToMainMenue()
{
    std::cout << "\nPress any key to go back to Main Menue...";
    system("pause>0");
    showMainMenueScreen();

    return;
}

mainMenueOptions chooseMainMenueOption()
{
    short choice = 0;
    std::cout << "Choose what do you want to do [1 to 8]: ";
    std::cin >> choice;
    return mainMenueOptions(choice);
}

void performMainMenueOption(mainMenueOptions mainMenueOption)
{
    switch (mainMenueOption)
    {
    case mainMenueOptions::eShowClientList:
        system("cls");
        showAllClientListScreen();
        goBackToMainMenue();
        break;
    case mainMenueOptions::eAddNewClient:
        system("cls");
        showAddNewClientsScreen();
        goBackToMainMenue();
        break;
    case mainMenueOptions::eDeleteClient:
        system("cls");
        showDeleteClientScreen();
        goBackToMainMenue();
        break;
    case mainMenueOptions::eUpdateClientInfo:
        system("cls");
        showUpdateClientScreen();
        goBackToMainMenue();
        break;
    case mainMenueOptions::eFindClient:
        system("cls");
        showFindClientScreen();
        goBackToMainMenue();
        break;
    case mainMenueOptions::eTransactions:
        system("cls");
        showTransactionsScreen();
        break;
    case mainMenueOptions::eManageUsers:
        system("cls");
        showManageUsersScreen();
        break;
    case mainMenueOptions::eExit:
        system("cls");
        //showEndScreen();
        login();
        break;
    default:
        break;
    }

    return;
}

void showMainMenueScreen()
{ 
    system("cls");

    std::cout << "#####################################################\n";
    std::cout << "\t\tMain Menue Screen\n";
    std::cout << "#####################################################\n";
    std::cout << "\t[1] Show Client List.\n";
    std::cout << "\t[2] Add New Client.\n";
    std::cout << "\t[3] Delete Client.\n";
    std::cout << "\t[4] Update Client Info.\n";
    std::cout << "\t[5] Find Client.\n";
    std::cout << "\t[6] Transactions\n"; 
    std::cout << "\t[7] Manage Users.\n";
    std::cout << "\t[8] Logout.\n";
    std::cout << "#####################################################\n";

    performMainMenueOption(chooseMainMenueOption());

    return;
}



void depositBalanceToClientByAccountNumber(std::string accountNumber, std::vector<Client>& clientList,int depositAmount)
{
    char answer = 'n';

    std::cout << "\nare you sure you want to perform this transaction? [Y/N]: ";
    std::cin >> answer;

    if (answer == 'y' || answer == 'Y')
    {
        for(Client&client:clientList)
        { 
            if (client.accountNumber == accountNumber)
            {
                client.accountBalance += depositAmount;
                saveClientDataToFile(clientFileName, clientList);
                std::cout << "\nDeposit Done Successfully. New balance is: " << client.accountBalance << std::endl;
                return;
            }
        }
    }

    return;
}

void withdrawBalanceFromClientByAccountNumber(std::string accountNumber, std::vector<Client>& clientList, int withdrawAmount)
{
    char answer = 'n';

    std::cout << "\nare you sure you want to perform this transaction? [Y/N]: ";
    std::cin >> answer;

    if (answer == 'y' || answer == 'Y')
    {
        for (Client& client : clientList)
        {
            if (client.accountNumber == accountNumber)
            {
                client.accountBalance -= withdrawAmount;
                saveClientDataToFile(clientFileName, clientList);
                std::cout << "\nWithdraw Done Successfully. New balance is: " << client.accountBalance << std::endl;

                return;
            }
        }
    }

    return;
}

void printClientBalance(Client client)
{
    std::cout << "| " << std::setw(15) << std::left << client.accountNumber;
    std::cout << "| " << std::setw(40) << std::left << client.name;
    std::cout << "| " << std::setw(12) << std::left << client.accountBalance;

    return;
}

void printAllClientsBalances(std::vector<Client> clientList)
{
    int totalBalances = 0;

    std::cout << "\n\t\t\t\tClient List (" << clientList.size() << ") Client(s).";
    std::cout << "\n________________________________________________________________________________________________\n" << std::endl;

    std::cout << "| " << std::left << std::setw(15) << "Account Number";
    std::cout << "| " << std::left << std::setw(40) << "Client Name";
    std::cout << "| " << std::left << std::setw(12) << "Balance";

    std::cout << "\n________________________________________________________________________________________________\n" << std::endl;

    for (Client client : clientList)
    {
        totalBalances += client.accountBalance;
        printClientBalance(client);
        std::cout << std::endl;
    }
    std::cout << "________________________________________________________________________________________________\n" << std::endl;

    std::cout << "\n\t\t\t\tTotal Balances = " << totalBalances << std::endl;

    return;
}

void showDepositScreen()
{
    std::cout << "-------------------------------------\n";
    std::cout << "\tDeposit Screen\n";
    std::cout << "-------------------------------------\n";

    std::vector<Client> clientList = loadClientDataFromFile(clientFileName);
    Client client;
    
    std::string accountNumber = readClientAccountNumber();
    int depositAmount = 0;

    while (!findClientByAccountNumber(accountNumber, clientList, client))
    {
        std::cout << "Client with (" << accountNumber << ") does NOT exist." << std::endl;
        accountNumber = readClientAccountNumber();
    }

    printClientCard(client);

    std::cout << "\nPlease enter deposit amount: ";
    std::cin >> depositAmount;

    depositBalanceToClientByAccountNumber(accountNumber, clientList, depositAmount);

    return;
}

void showWithdrawScreen()
{
    std::cout << "-------------------------------------\n";
    std::cout << "\tWithdraw Screen\n";
    std::cout << "-------------------------------------\n";

    std::vector<Client> clientList = loadClientDataFromFile(clientFileName);
    Client client;

    std::string accountNumber = readClientAccountNumber();
    int withdrawAmount = 0;

    while (!findClientByAccountNumber(accountNumber, clientList, client))
    {
        std::cout << "Client with (" << accountNumber << ") does NOT exist." << std::endl;
        accountNumber = readClientAccountNumber();
    }

    printClientCard(client);

    std::cout << "\nPlease enter withdraw amount: ";
    std::cin >> withdrawAmount;

    while (client.accountBalance < withdrawAmount)
    {
        std::cout << "\nAmount exceeds the balancs, you can only withdraw up to : " << withdrawAmount << std::endl;
        std::cout << "Please enter withdraw amount: ";
        std::cin >> withdrawAmount;
    }

    withdrawBalanceFromClientByAccountNumber(accountNumber, clientList, withdrawAmount);

    return;
}

void showTotalBalancesScreen()
{
    std::vector<Client> clientList = loadClientDataFromFile(clientFileName);
    printAllClientsBalances(clientList);
}

void goBackToTransactionMenue()
{
    std::cout << "\nPress any key to go back to Transactions Menue...";
    system("pause>0");
    showTransactionsScreen();

    return;
} 

transactionMenueOptions chooseTranscationMenueOption()
{
    short choice = 0;
    std::cout << "Choose what do you want to do [1 to 4]: ";
    std::cin >> choice;
    return transactionMenueOptions(choice);
}

void performTransactionMenueOption(transactionMenueOptions transactionMenueOption)
{
    switch (transactionMenueOption)
    {
    case transactionMenueOptions::eDeposit:
        system("cls");
        showDepositScreen();
        goBackToTransactionMenue();
        break;
    case transactionMenueOptions::eWithdraw:
        system("cls");
        showWithdrawScreen();
        goBackToTransactionMenue();
        break;
    case transactionMenueOptions::eTotalBalances:
        system("cls");
        showTotalBalancesScreen();
        goBackToTransactionMenue();
        break;
    case transactionMenueOptions::eBackToMainMenue:
        system("cls");
        showMainMenueScreen();
        break;
    default:
        break;
    }
}

void showTransactionsScreen()
{
    if (!checkAccessPermission(mainMenuePermissions::eTransactionsPer))
    {
        showAccessDeniedMessage();
        goBackToMainMenue();
        return;
    }
    system("cls");

    std::cout << "#####################################################\n";
    std::cout << "\tTransactions Menue Screen\n";
    std::cout << "#####################################################\n";
    std::cout << "\t[1] Deposit.\n";
    std::cout << "\t[2] Withdraw.\n";
    std::cout << "\t[3] Total Balances.\n";
    std::cout << "\t[4] Main Menue.\n";
    std::cout << "#####################################################\n";

    performTransactionMenueOption(chooseTranscationMenueOption());

    return;
}



std::string convertUserRecordeToLine(User user, std::string seperator = "#//#")
{
    std::string userRecorde = "";

    userRecorde += user.userName + seperator;
    userRecorde += user.password + seperator;
    userRecorde += std::to_string(user.permissions);
      
    return userRecorde;
}

User convertUserLineToRecord(std::string line, std::string seperator = "#//#")
{
    User user;
    std::vector<std::string> userData;

    userData = splitString(line, seperator);

    user.userName = userData[0];
    user.password = userData[1];
    user.permissions = stoi(userData[2]);

    return user;
}

bool UserExistsByUserName(std::string userName, std::string fileName)
{
    std::fstream myFile;

    myFile.open(fileName, std::ios::in);
    
    if (myFile.is_open())
    {
        std::string line;
        User user;

        while (getline(myFile, line))
        {
            user = convertUserLineToRecord(line);
            if (user.userName == userName)
            {
                myFile.close();
                return true;
            }
        }
        myFile.close();
    }

    return false;
}

short readPermissionsToSet()
{
    int permission = 0;
    char choice = 'n';

    std::cout << "\nDo you want to give full access? [y/n]: ";
    std::cin >> choice;

    if (tolower(choice) == 'y')
    {
        return -1;
    }
    else
    {
        std::cout << "\nDo you want to give access to:" << std::endl;

        std::cout << "Show Client List? [y/n]: ";
        std::cin >> choice;
        if (tolower(choice) == 'y')
            permission += mainMenuePermissions::eShowClientListPer;

        std::cout << "\nAdd New Client? [y/n]: ";
        std::cin >> choice;
        if (tolower(choice) == 'y')
            permission += mainMenuePermissions::eAddNewClientPer;

        std::cout << "\nDelete Client? [y/n]: ";
        std::cin >> choice;
        if (tolower(choice) == 'y')
            permission += mainMenuePermissions::eDeleteClientPer;

        std::cout << "\nUpdate Client? [y/n]: ";
        std::cin >> choice;
        if (tolower(choice) == 'y')
            permission += mainMenuePermissions::eUpdateClientInfoPer;

        std::cout << "\nFind Client? [y/n]: ";
        std::cin >> choice;
        if (tolower(choice) == 'y')
            permission += mainMenuePermissions::eFindClientPer;

        std::cout << "\nTransactions? [y/n]: ";
        std::cin >> choice;
        if (tolower(choice) == 'y')
            permission += mainMenuePermissions::eTransactionsPer;

        std::cout << "\nManage Users? [y/n]: ";
        std::cin >> choice;
        if (tolower(choice) == 'y')
            permission += mainMenuePermissions::eManageUsersPer;
    }

    return permission;
}

User readUser()
{
    User user;

    std::cout << "Eenter Username: ";
    getline(std::cin >> std::ws, user.userName);

    while (UserExistsByUserName(user.userName, usersFileName))
    {
        std::cout << "User with Username (" << user.userName << ") already exists, Enter another Username: ";
        getline(std::cin >> std::ws, user.userName);
    }

    std::cout << "Enter Password: ";
    getline(std::cin >> std::ws, user.password);

    user.permissions = readPermissionsToSet();

    return user;
}

void addNewUser()
{
    User user = readUser();

    addDataLineToFile(usersFileName, convertUserRecordeToLine(user));

    return;
}

void addUsers()
{
    char addMore = 'Y';

    do
    {
        std::cout << "Adding New User\n" << std::endl;
        addNewUser ();

        std::cout << "\nUser Added Successfully, do you want to add more Users? [Y/N]: ";
        std::cin >> addMore;
    } while (toupper(addMore) == 'Y');

    return;
}

std::vector<User> loadUserDataFromFile(std::string fileName)
{
    std::fstream myFile;
    std::vector<User> userList;

    myFile.open(fileName, std::ios::in);

    if (myFile.is_open())
    {
        std::string dataLine;

        while (getline(myFile, dataLine))
        {
            userList.push_back(convertUserLineToRecord(dataLine));
        }

        myFile.close();
    }

    return userList;
}

void printUserRecord(User user)
{
    std::cout << "| " << std::setw(15) << std::left << user.userName;
    std::cout << "| " << std::setw(10) << std::left << user.password;
    std::cout << "| " << std::setw(40) << std::left << user.permissions;
   
    return;
}

void printAllUsersData(std::vector<User> userList)
{
    std::cout << "\n\t\t\t\tUsers List (" << userList.size() << ") User(s).";
    std::cout << "\n________________________________________________________________________________________________\n" << std::endl;

    std::cout << "| " << std::left << std::setw(15) << "User Name";
    std::cout << "| " << std::left << std::setw(10) << "Password";
    std::cout << "| " << std::left << std::setw(40) << "Permissions";


    std::cout << "\n________________________________________________________________________________________________\n" << std::endl;

    for (User user : userList)
    {
        printUserRecord(user);
        std::cout << std::endl;
    }
    std::cout << "________________________________________________________________________________________________\n" << std::endl;

    return;
}

std::string readUsername()
{
    std::string userName = "";

    std::cout << "Please enter Username: ";
    std::cin >> userName;

    return userName;
}

void printUserCard(User user)
{
    std::cout << "\nThe following is the extracted User record:\n" << std::endl;
    std::cout << "-------------------------------------\n";
    std::cout << "Username    : " << user.userName << std::endl;
    std::cout << "Password    : " << user.password << std::endl;
    std::cout << "Permissions : " << user.permissions << std::endl;
    std::cout << "-------------------------------------\n";

    return;
}

bool findeUserByUsername(std::string userName, std::vector<User> userList, User& user)
{
    for (User& u : userList)
    {
        if (u.userName == userName)
        {
            user = u;
            return true;
        }
    }
    return false;
}

bool markUserForDeleteByUsername(std::string userName, std::vector<User>& userList)
{
    for (User& user : userList)
    {
        if (user.userName == userName)
        {
            user.markForDelete = true;
        }
    }

    return false;
}

std::vector<User> saveUserdataToFile(std::string fileName, std::vector<User> userList)
{
    std::fstream myFile;
    myFile.open(fileName, std::ios::out);

    if (myFile.is_open())
    {
        std::string dataLine;

        for (User& user : userList)
        {
            if (user.markForDelete == false)
            {
                dataLine = convertUserRecordeToLine(user);
                myFile << dataLine << std::endl;
            }
        }

        myFile.close();
    }

    return userList;
}

bool deleteUserByUsername(std::string userName, std::vector<User>& userList)
{
    User user;
    char answer = 'n';

    if (userName == "Admin")
    {
        std::cout << "Admin Cannot be Deleted." << std::endl;
        return false;
    }

    else if (findeUserByUsername(userName, userList, user))
    {
        printUserCard(user);

        std::cout << "\n\nAre you sure you want to delete this User? [y/n]: ";
        std::cin >> answer;

        if (tolower(answer) == 'y')
        {
            markUserForDeleteByUsername(userName, userList);
            saveUserdataToFile(usersFileName, userList);

            userList = loadUserDataFromFile(usersFileName);

            std::cout << "User Deleted Successfully." << std::endl;
            return true;
        }
    }
    else
    {
        std::cout << "\nUser with Username (" << userName << ") is NOT Found!" << std::endl;
        return false;
    }
}

User changeUserRecord(std::string userName)
{
    User user;

    user.userName = userName;

    std::cout << "Enter Password: ";
    getline(std::cin >> std::ws, user.password);

    user.permissions = readPermissionsToSet();

    return user;
}

bool updateUserByUsername(std::string userName, std::vector<User>& userList)
{
    User user;
    char answer = 'n';

    if (findeUserByUsername(userName, userList, user))
    {
        printUserCard(user);

        std::cout << "\n\nAre you sure you want to update this User? [y/n]: ";
        std::cin >> answer;

        if (tolower(answer) == 'y')
        {
            for (User& u : userList)
            {
                if (u.userName == userName)
                {
                    u = changeUserRecord(userName);
                    break;
                }
            }
            saveUserdataToFile(usersFileName, userList);

            std::cout << "\nUser Updated Successfully." << std::endl;
            return true;
        }
    }
    else
    {
        std::cout << "\nUser with Username (" << userName << ") is NOT Found!" << std::endl;
        return false;
    }

}

bool findUserByUsernameAndPassword(std::string userName, std::string password, User& currentUser)
{
    std::vector<User> userList = loadUserDataFromFile(usersFileName);

    for (User& user : userList)
    {
        if (user.userName == userName && user.password == password)
        {
            currentUser = user;
            return true;
        }
    }

    return false;
}

bool checkAccessPermission(mainMenuePermissions permission)
{
    if (currentUser.permissions == mainMenuePermissions::eAllPer)
        return true;
    if ((currentUser.permissions & permission) == permission)
        return true;
    else
        return false;
}

void showAccessDeniedMessage()
{
    std::cout << "-------------------------------------\n";
    std::cout << "Access Denied,\n";
    std::cout << "You don't have Permission to do this,\n";
    std::cout << "Please contact your Admin.\n";
    std::cout << "-------------------------------------\n";

    return;
}

void showAllUsersList()
{
    std::vector<User> userList = loadUserDataFromFile(usersFileName);

    printAllUsersData(userList);

    return;
}

void showAddNewUserScreen()
{
    std::cout << "-------------------------------------\n";
    std::cout << "\tAdd New Users Screen\n";
    std::cout << "-------------------------------------\n";

    addUsers();

    return;
}

void showDeleteUserScreen()
{
    std::cout << "-------------------------------------\n";
    std::cout << "\tDelete User Screen\n";
    std::cout << "-------------------------------------\n";

    std::string userName = readUsername();
    std::vector<User> userList = loadUserDataFromFile(usersFileName);

    deleteUserByUsername(userName, userList);

    return;
}

void showUpdateUserScreen()
{
    std::cout << "-------------------------------------\n";
    std::cout << "\tUpdate User Screen\n";
    std::cout << "-------------------------------------\n";

    std::string userName = readUsername();
    std::vector<User> userList = loadUserDataFromFile(usersFileName);

    updateUserByUsername(userName, userList);

    return;
}

void showFindUserScreen()
{
    std::cout << "-------------------------------------\n";
    std::cout << "\tFind User Screen\n";
    std::cout << "-------------------------------------\n";

    std::string userName = readUsername();
    std::vector<User> userList = loadUserDataFromFile(usersFileName);
    User user;

    if (findeUserByUsername(userName, userList, user))
        printUserCard(user);
    else
        std::cout << "\nUser with Username(" << userName << ") is Not found!" << std::endl;

    return;
}

void goBackToManageUsersMenu()
{
    std::cout << "\nPress any key to go back to Manage Users Menue...";
    system("pause>0");
    showManageUsersScreen();

    return;
}

manageUsersMenueOptions chooseManageUserMenueOption()
{
    short choice = 0;
    std::cout << "Choose what do you want to do [1 to 6]: ";
    std::cin >> choice;
    return manageUsersMenueOptions(choice);
}

void performManageUsersMenueOption(manageUsersMenueOptions manageUsersMenueOption)
{
    switch (manageUsersMenueOption)
    {
    case manageUsersMenueOptions::eShowUserList:
        system("cls");
        showAllUsersList();
        goBackToManageUsersMenu();
        break;
    case manageUsersMenueOptions::eAddNewUser:
        system("cls");
        showAddNewUserScreen();
        goBackToManageUsersMenu();
        break;
    case manageUsersMenueOptions::eDeleteUser:
        system("cls");
        showDeleteUserScreen();
        goBackToManageUsersMenu();
        break;
    case manageUsersMenueOptions::eUpdateUser:
        system("cls");
        showUpdateUserScreen();
        goBackToManageUsersMenu();
        break;
    case manageUsersMenueOptions::eFindUser:
        system("cls");
        showFindUserScreen();
        goBackToManageUsersMenu();
        break;
    case manageUsersMenueOptions::eMainMenue:
        system("cls");
        showMainMenueScreen();
        break;
    default:
        break;
    }

    return;
}

void showManageUsersScreen()
{
    if (!checkAccessPermission(mainMenuePermissions::eManageUsersPer))
    {
        showAccessDeniedMessage();
        goBackToMainMenue();
        return;
    }

    system("cls");

    std::cout << "#####################################################\n";
    std::cout << "\tManage Users Menue Screen\n";
    std::cout << "#####################################################\n";
    std::cout << "\t[1] List Users.\n";
    std::cout << "\t[2] Add New User.\n";
    std::cout << "\t[3] Delete User.\n";
    std::cout << "\t[4] Update User.\n";
    std::cout << "\t[5] Find User.\n";
    std::cout << "\t[6] Main Menue.\n";
    std::cout << "#####################################################\n";

    performManageUsersMenueOption(chooseManageUserMenueOption());

    return;
}

void login()
{
    bool loginFaild = false;
    std::string userName, password;

    do
    {
        system("cls");

        std::cout << "-------------------------------------\n";
        std::cout << "\tLgoin Screen\n";
        std::cout << "-------------------------------------\n";

        if (loginFaild)
        {
            std::cout << "Invalid Username/Password!" << std::endl;
        }

        std::cout << "Please enter Username: ";
        std::cin >> userName;
        std::cout << "\nPlease enter Password: ";
        std::cin >> password;

        loginFaild = !findUserByUsernameAndPassword(userName, password, currentUser);

    } while (loginFaild);

    showMainMenueScreen();
}

int main()
{
    login();

    system("Pause");

    return 0;
}