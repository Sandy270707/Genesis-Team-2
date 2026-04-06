#include <iostream>
#include <algorithm>
using namespace std;

// 🔹 ABSTRACTION
class BaseSystem {
public:
    virtual void display() = 0;
};

// 🔹 INHERITANCE + ENCAPSULATION
class Bin : public BaseSystem {
private:
    int binId;
    string location;
    string wasteType;
    string fillLevel;
    int priority;
    int missedCount;

public:
    void setDetails() {
        cout << "\nEnter Bin ID: ";
        cin >> binId;

        cin.ignore();

        cout << "Enter Location: ";
        getline(cin, location);

        cout << "Enter Waste Type: ";
        getline(cin, wasteType);

        cout << "Enter Fill Level (Critical/High/Medium/Low): ";
        cin >> fillLevel;

        missedCount = 0;

        if (fillLevel == "Critical") {
            cout << "We will reach by tomorrow\n";
            priority = 3;
        } 
        else if (fillLevel == "High") {
            cout << "We will reach day after tomorrow\n";
            priority = 2;
        } 
        else if (fillLevel == "Medium") {
            cout << "We will reach after 2 days\n";
            priority = 1;
        } 
        else {
            priority = 0;
        }
    }

    int getPriority() { return priority; }
    void incrementMissed() { missedCount++; }
    int getMissed() { return missedCount; }
    string getFillLevel() { return fillLevel; }

    // 🔹 POLYMORPHISM
    void display() override {
        cout << "\nBin ID: " << binId;
        cout << "\nLocation: " << location;
        cout << "\nWaste Type: " << wasteType;
        cout << "\nFill Level: " << fillLevel;
        cout << "\nPriority: " << priority;
        cout << "\nMissed Count: " << missedCount << endl;
    }
};

// 🔹 INHERITANCE + POLYMORPHISM
class Collection : public BaseSystem {
private:
    string status;
    string timestamp;

public:
    void init(string fillLevel) {
        if (fillLevel == "Low")
            status = "Collection Not Required";
        else
            status = "Pending";

        timestamp = "N/A";
    }

    void collectorUpdate() {
        string pass;
        cout << "\n--- Collector Login ---\n";
        cout << "Enter password: ";
        cin >> pass;

        if (pass == "Genesis") {
            char confirm;
            cout << "Has waste been collected? (y/n): ";
            cin >> confirm;

            if (confirm == 'y' || confirm == 'Y') {
                status = "Collected";
                cout << "Enter date & time: ";
                cin.ignore();
                getline(cin, timestamp);
            }
        } else {
            cout << "Wrong password!\n";
        }
    }

    string getStatus() { return status; }

    void display() override {
        cout << "Status: " << status << endl;
        cout << "Timestamp: " << timestamp << endl;
    }
};

class Admin {
public:
    void verify(string status, Bin &b) {
        string pass;
        cout << "\n--- Admin Login ---\n";
        cout << "Enter password: ";
        cin >> pass;

        if (pass == "Team2") {
            if (status == "Collected") {
                cout << "Verified: YES\n";
            } else {
                cout << "Verified: NO (Missed Pickup)\n";
                b.incrementMissed();
            }
        } else {
            cout << "Wrong password!\n";
        }
    }
};

int main() {
    Bin b[50];
    Collection c[50];
    Admin a;

    int n = 0, choice;

    do {
        cout << "\n===== SMART WASTE SYSTEM =====\n";
        cout << "1. Add Bins\n";
        cout << "2. Collector Update\n";
        cout << "3. Admin Verify\n";
        cout << "4. View Report\n";
        cout << "5. Sort by Priority\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            cout << "Enter number of bins: ";
            cin >> n;

            for (int i = 0; i < n; i++) {
                cout << "\n--- Bin " << i + 1 << " ---";
                b[i].setDetails();
                c[i].init(b[i].getFillLevel());
            }
        }

        else if (choice == 2) {
            for (int i = 0; i < n; i++) {
                cout << "\nUpdating Bin " << i + 1;
                c[i].collectorUpdate();
            }
        }

        else if (choice == 3) {
            for (int i = 0; i < n; i++) {
                cout << "\nVerifying Bin " << i + 1;
                a.verify(c[i].getStatus(), b[i]);
            }
        }

        else if (choice == 4) {
            cout << "\n===== REPORT =====\n";

            for (int i = 0; i < n; i++) {
                cout << "\n----------------------";
                cout << "\nBin " << i + 1;
                cout << "\n----------------------";
                b[i].display();
                c[i].display();
            }

            int critical = 0, high = 0, medium = 0, low = 0;

            for (int i = 0; i < n; i++) {
                string level = b[i].getFillLevel();

                if (level == "Critical") critical++;
                else if (level == "High") high++;
                else if (level == "Medium") medium++;
                else low++;
            }

            int total = critical + high + medium + low;

            if (total == 0) {
                cout << "No data available!\n";
            } else {

                
                cout << "\n===== WASTE LEVEL ANALYSIS =====\n";
                cout << "Scale: Each # = 2%\n\n";

                auto printBar = [](string label, int count, int total) {
                    int percent = (count * 100) / total;
                    int bars = percent / 2;

                    cout << label << " | ";

                    for (int i = 0; i < bars; i++) {
                        cout << "#";   // better visual
                    }

                    cout << " " << percent << "%" << endl;
                };

                printBar("Critical", critical, total);
                printBar("High    ", high, total);
                printBar("Medium  ", medium, total);
                printBar("Low     ", low, total);
            }
        }

        else if (choice == 5) {
            for (int i = 0; i < n - 1; i++) {
                int maxIdx = i;

                for (int j = i + 1; j < n; j++) {
                    if (b[j].getPriority() > b[maxIdx].getPriority()) {
                        maxIdx = j;
                    }
                }

                swap(b[i], b[maxIdx]);
                swap(c[i], c[maxIdx]);
            }

            cout << "\nSorted by Priority (Critical → Low)\n";

            for (int i = 0; i < n; i++) {
                cout << "\n----------------------";
                cout << "\nBin " << i + 1;
                cout << "\n----------------------";
                b[i].display();
                c[i].display();
            }
        }

    } while (choice != 6);

    return 0;
}