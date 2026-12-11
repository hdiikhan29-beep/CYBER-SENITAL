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
        }
    }

    void showReports(string currentUser, bool isAdmin) {
        simulateProcessing("Fetching encrypted security logs", 3, 400);
        bool found = false;
        cout << "\n--- SECURITY LOGS & REPORTS (" << currentUser << ") ---\n";

        for (int i = 0; i < count; i++) {
            if (isAdmin || reportOwners[i] == currentUser) {
                cout << "- [" << reportOwners[i] << "] " << reports[i] << endl;
                found = true;
            }
        }

        if (!found) {
            cout << "No reports available for your account.\n";
        }
    }

    void saveReports(string currentUser, bool isAdmin) {
        simulateProcessing("Encrypting and saving reports to disk", 4, 400);
        string filename = isAdmin ? "admin_all_reports.txt" : (currentUser + "_report.txt");
        ofstream file(filename);

        if (!file) {
            cout << "[ERROR] Could not open " << filename << " for writing!\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            if (isAdmin || reportOwners[i] == currentUser) {
                file << "[" << reportOwners[i] << "] " << reports[i] << endl;
            }
        }

        file.close();
        cout << "Reports saved successfully to " << filename << "!\n";
    }
};
