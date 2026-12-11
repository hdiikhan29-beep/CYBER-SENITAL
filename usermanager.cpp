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
        ifstream file(blockFile);
        string u;
        while (file >> u) {
            if (blockedCount < 20) {
                blockedUsers[blockedCount++] = u;
            }
        }
        file.close();
    }

    void saveBlockedUsers() {
        ofstream file(blockFile);
        for (int i = 0; i < blockedCount; i++) {
            file << blockedUsers[i] << endl;
        }
        file.close();
    }

    bool isUserBlocked(string u) {
        for (int i = 0; i < blockedCount; i++) {
            if (blockedUsers[i] == u)
                return true;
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

        simulateProcessing("Verifying identity in database", 3, 350);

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
            cout << "[ACCESS DENIED] Account '" << u << "' is BLOCKED due to failed attempts!\n";
            cout << "Contact Admin to unblock your account.\n";
            return false;
        }

        if (passwords[userIndex] == "PENDING") {
            cout << "[FIRST-TIME LOGIN] Your account was created by Admin.\n";
            cout << "Please create your new password: ";
            if (!(cin >> p)) {
                clearInputBuffer();
                cout << "[ERROR] Invalid password input!\n";
                return false;
            }
            passwords[userIndex] = p;
            simulateProcessing("Securing credentials", 3, 400);
            cout << "[SUCCESS] Password set! Welcome, " << u << " (USER)!\n";
            loggedInUser = u;
            isAdmin = false;
            return true;
        }

        int attempts = 0;
        while (attempts < 3) {
            cout << "Password: ";
            if (!(cin >> p)) {
                clearInputBuffer();
                cout << "[ERROR] Invalid password input!\n";
                continue;
            }

            simulateProcessing("Authenticating", 2, 350);

            if (passwords[userIndex] == p) {
                cout << "[SUCCESS] Welcome, " << u << (isAdminFlag[userIndex] ? " (ADMIN)" : " (USER)") << "!\n";
                loggedInUser = u;
                isAdmin = isAdminFlag[userIndex];
                return true;
            }

            attempts++;
            if (!isAdminFlag[userIndex]) {
                cout << "[WARNING] Wrong password! Attempts left: " << (3 - attempts) << endl;
            } else {
                cout << "[WARNING] Wrong Admin password!\n";
            }
        }

        if (!isAdminFlag[userIndex]) {
            blockUser(u);
            cout << "\n[SECURITY ALERT] 3 failed attempts! User '" << u << "' has been BLOCKED and saved to " << blockFile << ".\n";
        }
        return false;
    }

    void viewBlockedUsers() {
        loadBlockedUsers();
        cout << "\n--- BLOCKED USERS LIST ---\n";
        if (blockedCount == 0) {
            cout << "No users are currently blocked.\n";
            return;
        }
        for (int i = 0; i < blockedCount; i++) {
            cout << i + 1 << ". " << blockedUsers[i] << endl;
        }
    }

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

        simulateProcessing("Updating security clearance", 3, 400);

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
            cout << "[SUCCESS] User '" << target << "' has been UNBLOCKED!\n";
        } else {
            cout << "[ERROR] User '" << target << "' not found in blocked list.\n";
        }
    }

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
                cout << "[ERROR] Username '" << newU << "' already exists!\n";
                return;
            }
        }

        simulateProcessing("Provisioning user slot", 3, 400);

        usernames[userCount] = newU;
        passwords[userCount] = "PENDING";
        isAdminFlag[userCount] = false;
        userCount++;

        cout << "[SUCCESS] User '" << newU << "' added! They will set their password upon first login.\n";
    }
};
