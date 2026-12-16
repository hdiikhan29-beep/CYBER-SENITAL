#include <iostream>
#include <string>
#include <fstream>

#ifdef _WIN32
    #include <direct.h>
    #define GETCWD _getcwd
#else
    #include <unistd.h>
    #define GETCWD getcwd
#endif

using namespace std;

// CONSOLE FUNCTIONS

void clearInputBuffer() {
    cin.clear();
    cin.ignore(10000, '\n');
}

void clearScreen() {
    // Screen clearing disabled to prevent automatic scrolling/jumping.
}

void pauseAndClear() {
    cout << "\nPress Enter to continue...";
    clearInputBuffer();
    cin.get();
    clearScreen();
}

void simulateProcessing(string message, int steps = 4, int delayMs = 450) {
    (void)steps;
    (void)delayMs;
    cout << message << endl;
}
// REPORT MANAGER

class ReportManager {
private:
    string reportOwners[100];
    string reports[100];
    int count = 0;

public:

    void addReport(string owner, string report) {
        if (count < 100) {
            reportOwners[count] = owner;
            reports[count] = report;
            count++;
        } else {
            cout << "[WARNING] Report limit reached. This report was not stored.\n";
        }
    }

    void showReports(string currentUser, bool isAdmin) {
        simulateProcessing("Fetching security reports", 3, 400);

        bool found = false;

        cout << "\n--- SECURITY LOGS & REPORTS ("
             << currentUser << ") ---\n";

        for (int i = 0; i < count; i++) {

            if (isAdmin || reportOwners[i] == currentUser) {
                cout << "- [" << reportOwners[i] << "] "
                     << reports[i] << endl;

                found = true;
            }
        }

        if (!found) {
            cout << "No reports available for your account.\n";
        }
    }

    // UPDATED REPORT SAVING FUNCTION

    void saveReports(string currentUser, bool isAdmin) {

        string filename = isAdmin
            ? "admin_all_reports.txt"
            : (currentUser + "_report.txt");

        // Save in the current working directory
        const string relativePath = "./" + filename;

        char workingDirectory[4096];

        bool haveWorkingDirectory =
            (GETCWD(workingDirectory, sizeof(workingDirectory)) != NULL);

        cout << "\n--- SAVING SECURITY REPORTS ---\n";

        if (haveWorkingDirectory) {
            cout << "[LOCATION] "
                 << workingDirectory << "/" << filename << "\n";
        } else {
            cout << "[LOCATION] " << relativePath
                 << " (relative to current directory)\n";
        }

        // Create or overwrite the report file

        ofstream file(relativePath.c_str(), ios::out | ios::trunc);

        if (!file.is_open()) {
            cout << "[ERROR] Could not create report file: "
                 << relativePath << "\n";

            cout << "Check that the current directory exists "
                 << "and is writable.\n";

            return;
        }

        int savedCount = 0;

        // Write user-specific or admin reports

        for (int i = 0; i < count; i++) {

            if (isAdmin || reportOwners[i] == currentUser) {

                file << "[" << reportOwners[i] << "] "
                     << reports[i] << '\n';

                savedCount++;
            }
        }

        // Check writing operation

        file.flush();

        if (!file.good()) {
            cout << "[ERROR] A problem occurred while writing "
                 << "the report file.\n";

            file.close();
            return;
        }

        file.close();

        if (file.fail()) {
            cout << "[ERROR] The report file could not be "
                 << "closed correctly.\n";

            return;
        }

        cout << "\n[SUCCESS] Reports saved successfully.\n";

        cout << "[FILE] " << filename << "\n";

        cout << "[RECORDS] " << savedCount
             << " report(s) written.\n";

        if (savedCount == 0) {
            cout << "[NOTE] The file was created, "
                 << "but there were no reports to export.\n";
        }

        cout << "[FULL PATH] ";

        if (haveWorkingDirectory) {
            cout << workingDirectory << "/" << filename << "\n";
        } else {
            cout << relativePath << "\n";
        }
    }
};

// USER MANAGER

class UserManager {
private:

    string usernames[20] = {"admin", "ali", "sara"};

    string passwords[20] = {"Admin123", "Ali123", "Sara123"};

    bool isAdminFlag[20] = {true, false, false};

    int userCount = 3;

    string blockedUsers[20];

    int blockedCount = 0;

    const string blockFile = "blocked_users.txt";

    void loadBlockedUsers() {

        blockedCount = 0;

        ifstream file(blockFile.c_str());

        string u;

        while (file >> u) {

            if (blockedCount < 20) {
                blockedUsers[blockedCount++] = u;
            }
        }

        file.close();
    }

    void saveBlockedUsers() {

        ofstream file(blockFile.c_str());

        if (!file.is_open()) {
            cout << "[ERROR] Could not save blocked users.\n";
            return;
        }

        for (int i = 0; i < blockedCount; i++) {
            file << blockedUsers[i] << endl;
        }

        file.close();
    }

    bool isUserBlocked(string u) {

        for (int i = 0; i < blockedCount; i++) {

            if (blockedUsers[i] == u) {
                return true;
            }
        }

        return false;
    }

    void blockUser(string u) {

        if (!isUserBlocked(u) && blockedCount < 20) {

            blockedUsers[blockedCount++] = u;

            saveBlockedUsers();
        }
    }

public:

    UserManager() {
        loadBlockedUsers();
    }

    // LOGIN SYSTEM

    bool login(string &loggedInUser, bool &isAdmin) {

        loadBlockedUsers();

        string u, p;

        cout << "\n=== CYBER SENTINEL LOGIN ===\n";

        cout << "Username: ";

        if (!(cin >> u)) {

            clearInputBuffer();

            cout << "[ERROR] Invalid username input!\n";

            return false;
        }

        simulateProcessing("Verifying identity", 3, 350);

        int userIndex = -1;

        for (int i = 0; i < userCount; i++) {

            if (usernames[i] == u) {

                userIndex = i;

                break;
            }
        }

        if (userIndex == -1) {

            cout << "[ERROR] User does not exist!\n";

            return false;
        }

        if (!isAdminFlag[userIndex] && isUserBlocked(u)) {

            cout << "[ACCESS DENIED] Account '" << u
                 << "' is BLOCKED due to failed attempts!\n";

            cout << "Contact Admin to unblock your account.\n";

            return false;
        }

        // FIRST-TIME LOGIN

        if (passwords[userIndex] == "PENDING") {

            cout << "[FIRST-TIME LOGIN] Your account "
                 << "was created by Admin.\n";

            cout << "Please create your new password: ";

            if (!(cin >> p)) {

                clearInputBuffer();

                cout << "[ERROR] Invalid password input!\n";

                return false;
            }

            passwords[userIndex] = p;

            simulateProcessing("Setting account password", 3, 400);

            cout << "[SUCCESS] Password set! Welcome, "
                 << u << " (USER)!\n";

            loggedInUser = u;

            isAdmin = false;

            return true;
        }

        // PASSWORD VERIFICATION

        int attempts = 0;

        while (attempts < 3) {

            cout << "Password: ";

            if (!(cin >> p)) {

                clearInputBuffer();

                cout << "[ERROR] Invalid password input!\n";

                return false;
            }

            simulateProcessing("Authenticating", 2, 350);

            if (passwords[userIndex] == p) {

                cout << "[SUCCESS] Welcome, " << u
                     << (isAdminFlag[userIndex]
                         ? " (ADMIN)" : " (USER)") << "!\n";

                loggedInUser = u;

                isAdmin = isAdminFlag[userIndex];

                return true;
            }

            attempts++;

            if (!isAdminFlag[userIndex]) {

                cout << "[WARNING] Wrong password! Attempts left: "
                     << (3 - attempts) << endl;

            } else {

                cout << "[WARNING] Wrong Admin password!\n";
            }
        }

        // AUTO BLOCK AFTER THREE FAILED ATTEMPTS

        if (!isAdminFlag[userIndex]) {

            blockUser(u);

            cout << "\n[SECURITY ALERT] 3 failed attempts! User '"
                 << u << "' has been BLOCKED and saved to "
                 << blockFile << ".\n";
        }

        return false;
    }

    // VIEW BLOCKED USERS

    void viewBlockedUsers() {

        loadBlockedUsers();

        cout << "\n--- BLOCKED USERS LIST ---\n";

        if (blockedCount == 0) {

            cout << "No users are currently blocked.\n";

            return;
        }

        for (int i = 0; i < blockedCount; i++) {

            cout << i + 1 << ". "
                 << blockedUsers[i] << endl;
        }
    }

    // UNBLOCK USER

    void unblockUser() {

        loadBlockedUsers();

        if (blockedCount == 0) {

            cout << "No blocked users to unblock.\n";

            return;
        }

        viewBlockedUsers();

        string target;

        cout << "Enter username to UNBLOCK: ";

        if (!(cin >> target)) {

            clearInputBuffer();

            cout << "[ERROR] Invalid input!\n";

            return;
        }

        simulateProcessing("Updating account status", 3, 400);

        bool found = false;

        for (int i = 0; i < blockedCount; i++) {

            if (blockedUsers[i] == target) {

                for (int j = i; j < blockedCount - 1; j++) {

                    blockedUsers[j] = blockedUsers[j + 1];
                }

                blockedCount--;

                found = true;

                break;
            }
        }

        if (found) {

            saveBlockedUsers();

            cout << "[SUCCESS] User '" << target
                 << "' has been UNBLOCKED!\n";

        } else {

            cout << "[ERROR] User '" << target
                 << "' not found in blocked list.\n";
        }
    }

    // REGISTER NEW USER

    void registerUser() {

        if (userCount >= 20) {

            cout << "User limit reached!\n";

            return;
        }

        string newU;

        cout << "Enter new username to authorize: ";

        if (!(cin >> newU)) {

            clearInputBuffer();

            cout << "[ERROR] Invalid username input!\n";

            return;
        }

        for (int i = 0; i < userCount; i++) {

            if (usernames[i] == newU) {

                cout << "[ERROR] Username '" << newU
                     << "' already exists!\n";

                return;
            }
        }

        simulateProcessing("Creating user account", 3, 400);

        usernames[userCount] = newU;

        passwords[userCount] = "PENDING";

        isAdminFlag[userCount] = false;

        userCount++;

        cout << "[SUCCESS] User '" << newU
             << "' added! They will set their password "
             << "upon first login.\n";
    }
};

// PASSWORD CHECKER

class PasswordChecker {
public:

    string checkPassword(string pass) {

        bool upper = false;
        bool lower = false;
        bool digit = false;
        bool special = false;

        for (size_t i = 0; i < pass.length(); i++) {

            char c = pass[i];

            if (c >= 'A' && c <= 'Z')
                upper = true;

            else if (c >= 'a' && c <= 'z')
                lower = true;

            else if (c >= '0' && c <= '9')
                digit = true;

            else
                special = true;
        }

        if (pass.length() >= 8 && upper && lower
            && digit && special) {

            return "Strong Password";
        }

        if (pass.length() >= 6 && (upper || lower) && digit) {

            return "Medium Password";
        }

        return "Weak Password";
    }

    void run(ReportManager &report, string currentUser) {

        string pass;

        cout << "Enter password to evaluate: ";

        if (!(cin >> pass)) {

            clearInputBuffer();

            cout << "[ERROR] Invalid password input!\n";

            return;
        }

        simulateProcessing("Analyzing password character composition", 4, 450);

        string result = checkPassword(pass);

        cout << "Result: " << result << endl;

        report.addReport(currentUser, "Password Check: " + result);
    }
};

// BASE SCANNER CLASS

class Scanner {
public:

    virtual void scan(ReportManager &report, string currentUser) = 0;

    virtual ~Scanner() {
        
    }
};

// URL SCANNER

class URLScanner : public Scanner {
public:

    void scan(ReportManager &report, string currentUser) override {

        string url;

        bool suspicious = false;

        cout << "Enter URL: ";

        if (!(cin >> url)) {

            clearInputBuffer();

            cout << "[ERROR] Invalid URL input!\n";

            return;
        }

        simulateProcessing("Checking URL patterns", 5, 450);

        string temp = url;

        // CONVERT URL TO LOWERCASE

        for (size_t i = 0; i < temp.length(); i++) {

            if (temp[i] >= 'A' && temp[i] <= 'Z') {

                temp[i] = static_cast<char>(temp[i] + 32);
            }
        }

        // SUSPICIOUS URL PATTERNS

        if (temp.find("http://") == 0 ||
            temp.find("@") != string::npos ||
            temp.find("verify-account") != string::npos ||
            temp.find("free-prize") != string::npos ||
            temp.find("login-secure") != string::npos) {

            suspicious = true;
        }

        if (suspicious) {

            cout << "[ALERT] Suspicious URL pattern detected!\n";

            report.addReport(currentUser, "URL flagged: " + url);

        } else {

            cout << "[INFO] No configured suspicious pattern detected.\n";

            report.addReport(currentUser, "URL check completed: " + url);
        }
    }
};

// FILE SCANNER

class FileScanner : public Scanner {
public:

    void scan(ReportManager &report, string currentUser) override {

        string filename;

        cout << "Enter filename: ";

        if (!(cin >> filename)) {

            clearInputBuffer();

            cout << "[ERROR] Invalid filename input!\n";

            return;
        }

        simulateProcessing("Checking file existence and extension", 5, 450);

        ifstream file(filename.c_str());

        if (!file.is_open()) {

            cout << "[ERROR] File not found or cannot be opened!\n";

            report.addReport(currentUser, "File not found: " + filename);

            return;
        }

        file.close();

        size_t pos = filename.find_last_of('.');

        string ext = (pos != string::npos)
            ? filename.substr(pos + 1) : "";

        // CONVERT EXTENSION TO LOWERCASE

        for (size_t i = 0; i < ext.length(); i++) {

            if (ext[i] >= 'A' && ext[i] <= 'Z') {

                ext[i] = static_cast<char>(ext[i] + 32);
            }
        }

        string risky[] = {
            "exe", "bat", "cmd", "scr", "vbs", "js"
        };

        bool found = false;

        for (int i = 0; i < 6; i++) {

            if (ext == risky[i]) {

                found = true;

                break;
            }
        }

        if (found) {

            cout << "[WARNING] Potentially risky file type!\n";

            report.addReport(currentUser, "Risky extension: " + filename);

        } else {

            cout << "[INFO] No configured risky extension detected.\n";

            report.addReport(currentUser, "File extension check: " + filename);
        }
    }
};

// NETWORK THREAT DETECTOR

class AIThreatDetector : public Scanner {
private:

    string blockedIPs[50];

    int blockedCount = 0;

    bool isIPBlocked(string ip) {

        for (int i = 0; i < blockedCount; i++) {

            if (blockedIPs[i] == ip) {

                return true;
            }
        }

        return false;
    }

    // RULE-BASED RISK SCORE

    int calculateAIRiskScore(int port, string payload) {

        int score = 10;

        // CONVERT PAYLOAD TO LOWERCASE

        for (size_t i = 0; i < payload.length(); i++) {

            if (payload[i] >= 'A' && payload[i] <= 'Z') {

                payload[i] = static_cast<char>(payload[i] + 32);
            }
        }

        if (port == 21 || port == 22 || port == 23
            || port == 445 || port == 3389) {

            score += 35;
        }

        if (payload.find("select") != string::npos ||
            payload.find("drop") != string::npos ||
            payload.find("'or'1'='1") != string::npos) {

            score += 55;
        }

        if (payload.find("brute") != string::npos ||
            payload.find("admin") != string::npos ||
            payload.find("flood") != string::npos) {

            score += 50;
        }

        if (payload.find("<script>") != string::npos ||
            payload.find("malware") != string::npos) {

            score += 50;
        }

        return (score > 100) ? 100 : score;
    }

public:

    void scan(ReportManager &report, string currentUser) override {

        string ip, payload;

        int port;

        cout << "\n--- NETWORK THREAT HEURISTIC SCANNER ---\n";

        cout << "Enter Source IP: ";

        if (!(cin >> ip)) {

            clearInputBuffer();

            cout << "[ERROR] Invalid IP input!\n";

            return;
        }

        // CHECK BLOCKED IP

        if (isIPBlocked(ip)) {

            cout << "[BLOCKED] IP " << ip
                 << " is on this session's block list.\n";

            report.addReport(currentUser,
                "Heuristic scanner rejected blocked IP: " + ip);

            return;
        }

        cout << "Enter Target Port: ";

        if (!(cin >> port)) {

            clearInputBuffer();

            cout << "[ERROR] Invalid port input!\n";

            return;
        }

        // VALIDATE PORT

        if (port < 1 || port > 65535) {

            cout << "[ERROR] Port must be between 1 and 65535.\n";

            return;
        }

        cout << "Enter Packet Payload (one word): ";

        if (!(cin >> payload)) {


            
            clearInputBuffer();

            cout << "[ERROR] Invalid payload input!\n";

            return;
        }

        simulateProcessing("Running rule-based threat checks", 6, 450);

        int riskScore = calculateAIRiskScore(port, payload);

        cout << "[ANALYSIS] Heuristic risk score: "
             << riskScore << "%\n";

        if (riskScore >= 70) {

            cout << "[ALERT] High-risk pattern detected. IP "
                 << ip << " added to block list.\n";

            if (!isIPBlocked(ip) && blockedCount < 50) {

                blockedIPs[blockedCount++] = ip;
            }

            report.addReport(currentUser,
                "IP blocked by heuristic scanner: " + ip +
                " (Risk score: " + to_string(riskScore) + "%)");

        } else if (riskScore >= 40) {

            cout << "[WARNING] Suspicious patterns detected.\n";

            report.addReport(currentUser,
                "Suspicious IP: " + ip +
                " (Risk score: " + to_string(riskScore) + "%)");

        } else {

            cout << "[INFO] No configured high-risk pattern detected.\n";

            report.addReport(currentUser,
                "No configured high-risk pattern detected for IP: " +
                ip + " (Risk score: " +
                to_string(riskScore) + "%)");
        }
    }

    // VIEW BLOCKED IPs

    void showBlockedIPs() {

        cout << "\n--- SESSION BLOCKED IPs ---\n";

        if (blockedCount == 0) {

            cout << "No IPs currently blocked in this session.\n";

            return;
        }

        for (int i = 0; i < blockedCount; i++) {

            cout << i + 1 << ". "
                 << blockedIPs[i] << endl;
        }
    }
};

// MAIN FUNCTION

int main() {

    UserManager userManager;

    PasswordChecker password;

    URLScanner urlScanner;

    FileScanner fileScanner;

    AIThreatDetector aiDetector;

    ReportManager report;

    clearScreen();

    simulateProcessing("Initializing Cyber Sentinel", 4, 400);

    int appChoice;

    // MAIN APPLICATION MENU

    while (true) {

        cout << "\n====================================\n";

        cout << "       CYBER SENITEL SYSTEM        \n";

        cout << "====================================\n";

        cout << "1. Login\n";

        cout << "0. Exit Program\n";

        cout << "Choice: ";

        if (!(cin >> appChoice)) {

            if (cin.eof()) {
                break;
            }

            clearInputBuffer();

            cout << "[ERROR] Please enter a valid number!\n";

            continue;
        }

        if (appChoice == 0) {

            break;
        }

        if (appChoice != 1) {

            cout << "[ERROR] Invalid choice!\n";

            continue;
        }

        string currentUser;

        bool isAdmin = false;

        if (!userManager.login(currentUser, isAdmin)) {

            continue;
        }

        clearScreen();

        int choice = -1;

        // USER DASHBOARD

        do {

            cout << "===== DASHBOARD [" << currentUser
                 << (isAdmin ? " | ADMIN" : " | USER")
                 << "] =====\n";

            cout << "1. Password Checker\n";

            cout << "2. Phishing URL Detector\n";

            cout << "3. File Security Scanner\n";

            cout << "4. Network Threat Detector\n";

            cout << "5. View Blocked IPs\n";

            cout << "6. View Reports "
                 << (isAdmin
                     ? "(All Users + Admin)"
                     : "(My Reports Only)") << "\n";

            cout << "7. Save Reports to File\n";

            if (isAdmin) {

                cout << "8. [ADMIN] View Blocked Users\n";

                cout << "9. [ADMIN] Unblock a User\n";

                cout << "10. [ADMIN] Register New User "
                     << "(Username Only)\n";
            }

            cout << "0. Logout\n";

            cout << "Enter choice: ";

            if (!(cin >> choice)) {

                if (cin.eof()) {
                    return 0;
                }

                clearInputBuffer();

                cout << "[ERROR] Please enter a valid number!\n";

                choice = -1;

                pauseAndClear();

                continue;
            }

            clearScreen();

            // DASHBOARD OPTIONS

            switch (choice) {

                case 1:

                    password.run(report, currentUser);

                    break;

                case 2:

                    urlScanner.scan(report, currentUser);

                    break;

                case 3:

                    fileScanner.scan(report, currentUser);

                    break;

                case 4:

                    aiDetector.scan(report, currentUser);

                    break;

                case 5:

                    aiDetector.showBlockedIPs();

                    break;

                case 6:

                    report.showReports(currentUser, isAdmin);

                    break;

                case 7:

                    report.saveReports(currentUser, isAdmin);

                    break;

                case 8:

                    if (isAdmin)
                        userManager.viewBlockedUsers();
                    else
                        cout << "Invalid choice!\n";

                    break;

                case 9:

                    if (isAdmin)
                        userManager.unblockUser();
                    else
                        cout << "Invalid choice!\n";

                    break;
            

                case 10:

                    if (isAdmin)
                        userManager.registerUser();
                    else
                        cout << "Invalid choice!\n";

                    break;

                case 0:

                    simulateProcessing("Logging out", 3, 350);

                    break;

                default:

                    cout << "Invalid choice!\n";
            }

            if (choice != 0) {

                pauseAndClear();
            }

        } while (choice != 0);

        clearScreen();
    }

    simulateProcessing("Shutting down Cyber Sentinel", 3, 400);

    return 0;
}