#include <iostream>
#include <string>
#include <ctime>
using namespace std;

//-------------------------------------------------------------------------
struct Electronic {
    string name;
    float watts;
    float hours;
    float consumption;
};

struct User {
    string username;
    string password;
    string electricCompany;
    float ratePerKwh;
    Electronic electronics[100];
    int electronicCount;
    float totalConsumption;
};

//-------------------------------------------------------------------------
User users[100];
int userCount = 0;
int logInNum = -1;
bool exitProgram = false;

//-------------------------------------------------------------------------
//PROTOTYPESS
void registerUser();
void loginUser();
void forgotPassword();
bool Exit();
void delay(int seconds);
void loadingScreen();

void mainMenu();
void applianceManagement();
void addElectronic();
void viewElectronics();
void editElectronic();
void removeElectronic();
void viewHistory();
void settings();
void logout();

// -------------------------------------------------------------------------------------------
// LOGIN SYSYEM
int main() {
    int choice;
    loadingScreen();

    while (!exitProgram) {
        cout << "\n==================================\n";
        cout << "\tUSER LOGIN SYSTEM\n";
        cout << "==================================\n";
        cout << "[1] Register\n";
        cout << "[2] Login\n";
        cout << "[3] Forgot Password\n";
        cout << "[4] Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                forgotPassword();
                break;
            case 4:
                if (Exit()) {
				    exitProgram = true;
			    }
                break;
            default:
                cout << "Invalid choice!\n";
        }
    }
    return 0;
}

// ------------------------------------------------------------------------------------------


void registerUser() {
    cout << "\n============================\n";
    cout << "\tREGISTRATION\n";
    cout << "============================\n";
    cout << "Enter Username: ";
    cin >> users[userCount].username;
    cout << "Enter Password: ";
    cin >> users[userCount].password;
    cout << "Enter Electric Company: ";
    cin >> users[userCount].electricCompany;
    cout << "Enter Rate per kWh: ";
    cin >> users[userCount].ratePerKwh;
    users[userCount].electronicCount = 0;
    users[userCount].totalConsumption = 0;
    userCount = userCount + 1;
    cout << endl;
    cout << "Registration Successful!\n";
}




// ------------------------------------------------------------------------------------------

void loginUser() {
	string usernameInput, passwordInput;
    if (userCount == 0) {
        cout << "No registered users found." << endl << endl;
        return;
    }
    cout << "\n=====================\n";
    cout << "\tLOGIN\n";
    cout << "=====================\n";
    cout << "Enter Username: ";
    cin >> usernameInput;
    cout << "Enter Password: ";
    cin >> passwordInput;
    bool match = false;
    for (int i = 0; i < userCount; i++) {
        if (usernameInput == users[i].username && passwordInput == users[i].password) {
            logInNum = i;
            cout << endl;
            cout << "Logging in";
            for (int j = 0; j < 3; j++) {
                cout << ".";
                delay(1);
            }
            cout << "\nLogin Successful!" << endl << endl;
            cout << "USER INFORMATION" << endl;
            cout << "Username: " << users[i].username << endl;
            cout << "Electric Company: " << users[i].electricCompany << endl;
            cout << "Rate per kWh: " << users[i].ratePerKwh << endl;
            match = true;
            mainMenu();
            break;
        }
    }
    if (!match) {
        cout << "Invalid Username or Password." << endl;
    }
}

// ------------------------------------------------------------------------------------------


void forgotPassword() {
	string usernameInput, newPassword;
    if (userCount == 0) {
        cout << "Please register first" << endl;
        return;
    }
    cout << "Enter existing username: ";
    cin >> usernameInput;
    bool match = false;
    for (int i = 0; i < userCount; i++) {
        if (usernameInput == users[i].username) {
            cout << "Enter new password: ";
            cin >> newPassword;
            users[i].password = newPassword;
            cout << endl;
            cout << "PASSWORD CHANGED!" << endl;
            match = true;
            break;
        }
    }
    if (!match) {
    	cout << endl;
        cout << "Username not found!" << endl;
    }
}


// ------------------------------------------------------------------------------------------

bool Exit() {
    char confirm;
    cout << "Are you sure you want to exit? (Y/N): " << endl;
    cin >> confirm;
    cout << endl;
    if (confirm == 'Y' || confirm == 'y') {
        cout << "Thank you for using ELECTRICORE!" << endl;
        return true;
    } else {
        cout << "Returning to main menu.\n" << endl;
        return false;
    }
}

// ------------------------------------------------------------------------------------------

void loadingScreen() {
    cout << "Initializing ELECTRICORE System";
    for (int i = 0; i < 3; i++) {
        cout << ".";
        delay(1);
    }
    cout << endl;
    cout << endl;
    cout << "System Ready" << endl;
}

// ------------------------------------------------------------------------------------------
void delay(int seconds) {
    time_t start = time(0);
    while (difftime(time(0), start) < seconds){}
}


// ------------------------------------------------------------------------------------------
void mainMenu() {
    int choice;
    while (true) {
    cout << "\n=============================\n";
    cout << "\tTHE MAIN MENU\n";
    cout << "=============================\n";
        cout << "[1] Appliance Management\n";
        cout << "[2] View History\n";
        cout << "[3] Settings\n";
        cout << "[4] Logout\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                applianceManagement();
                break;
            case 2:
                viewHistory();
                break;
            case 3:
                settings();
                break;
            case 4:
                logout();
                return;
            default:
                cout << "Invalid choice!\n";
        }
    }
}

// ------------------------------------------------------------------------------------------
void applianceManagement() {
    int choice;
    bool back = false;

    while (!back) {
        cout << "\n===== APPLIANCE MANAGEMENT =====\n";
        cout << "[1] Add Electronic\n";
        cout << "[2] View All Electronics\n";
        cout << "[3] Edit Electronic\n";
        cout << "[4] Remove Electronic\n";
        cout << "[5] Back\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addElectronic();
                break;
            case 2:
                viewElectronics();
                break;
            case 3:
                editElectronic();
                break;
            case 4:
                removeElectronic();
                break;
            case 5:
                back = true;
                break;
            default:
                cout << "Invalid choice" << endl;
        }
    }
}


// ------------------------------------------------------------------------------------------

void addElectronic() {
    User &user = users[logInNum];
    for (int i = 0; i < user.electronicCount; i++) {
        cout << i + 1 << ". " << user.electronics[i].name << endl;
    }
    cout << "Enter name of electronic: ";
    cin >> user.electronics[user.electronicCount].name;
    cout << "Enter watts: ";
    cin >> user.electronics[user.electronicCount].watts;
    cout << "Enter the hours used of electronic: ";
    cin >> user.electronics[user.electronicCount].hours;
    user.electronics[user.electronicCount].consumption = (user.electronics[user.electronicCount].watts * user.electronics[user.electronicCount].hours) / 1000;
    user.totalConsumption += user.electronics[user.electronicCount].consumption;
    user.electronicCount++;
    cout << "Electronic Added Successfully" << endl;
}

// ------------------------------------------------------------------------------------------

void viewElectronics() {
    User &user = users[logInNum];
    if (user.electronicCount == 0) {
        cout << "No electronics recorded yet" << endl;
        return;
    }
    cout << "ELECTRONICS" << endl;
    for (int i = 0; i < user.electronicCount; i++) {
        cout << i + 1 << ". " << user.electronics[i].name << " | " << user.electronics[i].watts << "Watts | " << user.electronics[i].hours << " hrs | " << user.electronics[i].consumption << " kWh" << endl;
    }
}


// ------------------------------------------------------------------------------------------


void editElectronic() {
    int num;
    User &user = users[logInNum];
    if (user.electronicCount == 0) {
        cout << "No electronics recorded yet" << endl;
        return;
    }
    cout << endl;
    for (int i = 0; i < user.electronicCount; i++) {
        cout << i + 1 << ". " << user.electronics[i].name << endl;
    }
    cout << "Enter the number of the electronic to edit: ";
    cin >> num;
    num--;

    if (num >= 0 && num < user.electronicCount) {
        cout << "Enter new watts: ";
        cin >> user.electronics[num].watts;
        cout << "Enter new hours: ";
        cin >> user.electronics[num].hours;
        user.electronics[num].consumption =
            (user.electronics[num].watts * user.electronics[num].hours) / 1000;
        cout << "updated successfully" << endl;
    } else {
        cout << "Invalid number" << endl;
    }
}



// ------------------------------------------------------------------------------------------

void removeElectronic() {
    User &user = users[logInNum];
    int num;
    if (user.electronicCount == 0) {
        cout << "No electronics recorded yet" << endl;
        return;
    }
    cout << endl;
    for (int i = 0; i < user.electronicCount; i++) {
        cout << i + 1 << ". " << user.electronics[i].name << endl;
    }
    cout << "Enter the number of the electronic to delete: ";
    cin >> num;
    num--;

    if (num >= 0 && num < user.electronicCount) {
        for (int i = num; i < user.electronicCount - 1; i++) {
            user.electronics[i] = user.electronics[i + 1];
        }
        user.electronicCount--;
        cout << "Electronic deleted successfully" << endl;
    } else {
        cout << "Invalid number" << endl;
    }
}


// ------------------------------------------------------------------------------------------
void viewHistory() {
    User &user = users[logInNum];
    cout << endl;
    cout << "\n===== CONSUMPTION =====\n";
    cout << "Username: " << user.username << endl;
    cout << "Electric Company: " << user.electricCompany << endl;
    cout << "Rate per kWh: " << user.ratePerKwh << endl;
    cout << "Total Electronics Recorded: " << user.electronicCount << endl;

    if (user.electronicCount == 0) {
        cout << "No electronics recorded yet" << endl;
        return;
    }

    for (int i = 0; i < user.electronicCount; i++) {
        cout << i + 1 << ". " << user.electronics[i].name
             << " | Consumption: " << user.electronics[i].consumption << " kWh" << endl;
    }

    float totalCost = user.totalConsumption * user.ratePerKwh;
    cout << "Total Consumption: " << user.totalConsumption << " kWh" << endl;
    cout << "Total Cost: " << totalCost << " php" << endl;
}

// ------------------------------------------------------------------------------------------

void settings() {
    int choice;
    bool back = false;
    User &user = users[logInNum];
    while (!back) {
        cout << "\n===== SETTINGS =====\n";
        cout << "[1] Change Electric Company" << endl;
        cout << "[2] View User Info" <<endl ;
        cout << "[3] Change Rate per kWh" << endl;
        cout << "[4] Back" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter new Electric Company: ";
                cin >> user.electricCompany;
                cout << "updated successfully" << endl;
                break;
            case 2:
                cout << "Username: " << user.username << "\n";
                cout << "Electric Company: " << user.electricCompany << "\n";
                cout << "Rate per kWh: " << user.ratePerKwh << "\n";
                break;
            case 3:
                cout << "Enter new rate per kWh: ";
                cin >> user.ratePerKwh;
                cout << "updated successfully" << endl;
                break;
            case 4:
                back = true;
                break;
            default:
                cout << "Invalid choice" << endl;
        }
    }
}

// ------------------------------------------------------------------------------------------

void logout() {
    cout << "Logging out" << endl;
    for (int i = 0; i < 3; i++) {
        cout << ".";
        delay(1);
    }
    cout << "\nLogout successful" << endl;
    logInNum = -1;
}

