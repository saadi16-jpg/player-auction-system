#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <cmath>
#include <unordered_set>

using namespace std;

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) {
            return 4; // Safe exit fallback on EOF
        }
        cout << "Invalid input. Please enter a valid integer.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && isfinite(value)) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        if (cin.eof()) {
            return -1.0;
        }
        cout << "Invalid amount. Please enter a valid finite number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

class Player {
private:
    int id;
    string name;
    string role;
    double basePrice;
    double soldPrice;
    string teamName;
    bool isSold;

public:
    Player(int pId, string pName, string pRole, double price)
        : id(pId),
          name(move(pName)),
          role(move(pRole)),
          basePrice(price > 0.0 && isfinite(price) ? price : 0.0),
          soldPrice(0.0),
          teamName("Unsold"),
          isSold(false) {}

    int getId() const { return id; }
    const string& getName() const { return name; }
    const string& getRole() const { return role; }
    double getBasePrice() const { return basePrice; }
    bool getStatus() const { return isSold; }

    bool sellPlayer(const string& team, double finalPrice) {
        if (isSold || team.empty() || !isfinite(finalPrice) || finalPrice < basePrice) {
            return false;
        }
        teamName = team;
        soldPrice = finalPrice;
        isSold = true;
        return true;
    }

    void display() const {
        cout << left << setw(6) << id
             << setw(18) << name
             << setw(15) << role
             << "$" << setw(11) << fixed << setprecision(0) << basePrice
             << setw(18) << (isSold ? teamName : "Available");
        if (isSold) {
            cout << "$" << fixed << setprecision(0) << soldPrice;
        } else {
            cout << "-";
        }
        cout << '\n';
    }
};

class Team {
private:
    string name;
    double budget;
    vector<string> squad;

public:
    Team(string tName, double initialBudget)
        : name(move(tName)),
          budget(initialBudget >= 0.0 && isfinite(initialBudget) ? initialBudget : 0.0) {}

    const string& getName() const { return name; }
    double getBudget() const { return budget; }

    bool buyPlayer(const string& playerName, double bidAmount) {
        if (playerName.empty() || !isfinite(bidAmount) || bidAmount <= 0.0 || bidAmount > budget) {
            return false;
        }
        budget -= bidAmount;
        if (budget < 1e-6) {
            budget = 0.0; // Avoid tiny floating-point dust like -0.0000000001
        }
        squad.push_back(playerName);
        return true;
    }

    void showTeam() const {
        cout << "\nTeam: " << name
             << " | Remaining Budget: $" << fixed << setprecision(0) << budget
             << "\nSquad: ";
        if (squad.empty()) {
            cout << "No players bought yet.";
        } else {
            for (size_t i = 0; i < squad.size(); i++) {
                cout << squad[i] << (i + 1 < squad.size() ? ", " : "");
            }
        }
        cout << '\n';
    }
};

int main() {
    vector<Player> players = {
        Player(101, "Babar Azam", "Batsman", 50000),
        Player(102, "Shaheen Afridi", "Bowler", 45000),
        Player(103, "Shadab Khan", "All-Rounder", 40000),
        Player(104, "Mohammad Rizwan", "Wicket-Keeper", 45000),
        Player(105, "Haris Rauf", "Bowler", 35000)
    };

    // Guard against duplicate IDs in initial list
    unordered_set<int> seenIds;
    vector<Player> validPlayers;
    for (const auto& p : players) {
        if (p.getId() > 0 && seenIds.insert(p.getId()).second) {
            validPlayers.push_back(p);
        }
    }
    players = move(validPlayers);

    vector<Team> teams = {
        Team("Lahore Qalandars", 150000),
        Team("Karachi Kings", 150000)
    };

    while (true) {
        cout << "\n--- PLAYER AUCTION SYSTEM ---\n"
             << "1. View All Players\n"
             << "2. Start Bidding on a Player\n"
             << "3. View Team Squads & Budgets\n"
             << "4. Exit\n";

        int choice = readInt("Enter choice: ");

        if (choice == 1) {
            cout << "\n" << left << setw(6) << "ID"
                 << setw(18) << "Name"
                 << setw(15) << "Role"
                 << setw(12) << "Base"
                 << setw(18) << "Status"
                 << "Sold Price\n"
                 << string(79, '-') << '\n';
            for (const auto& p : players) {
                p.display();
            }
        } else if (choice == 2) {
            if (teams.size() < 2) {
                cout << "At least two teams are required for bidding.\n";
                continue;
            }

            int pId = readInt("Enter Player ID to auction: ");
            bool found = false;

            for (auto& p : players) {
                if (p.getId() == pId) {
                    found = true;
                    if (p.getStatus()) {
                        cout << "Player is already sold!\n";
                        break;
                    }

                    cout << "Auctioning: " << p.getName()
                         << " (Base Price: $" << fixed << setprecision(0) << p.getBasePrice() << ")\n";
                    for (size_t i = 0; i < teams.size(); i++) {
                        cout << (i + 1) << ". " << teams[i].getName()
                             << " (Budget: $" << fixed << setprecision(0) << teams[i].getBudget() << ")\n";
                    }

                    int tIdx = readInt("Select Winning Team (1-" + to_string(teams.size()) + "): ");
                    if (tIdx < 1 || static_cast<size_t>(tIdx) > teams.size()) {
                        cout << "Invalid team selection.\n";
                        break;
                    }

                    double bid = readDouble("Enter Final Bid Amount: $");
                    if (!isfinite(bid) || bid <= 0.0) {
                        cout << "Invalid or non-positive bid amount.\n";
                        break;
                    }
                    if (bid < p.getBasePrice()) {
                        cout << "Bid cannot be lower than base price!\n";
                        break;
                    }

                    Team& winningTeam = teams[static_cast<size_t>(tIdx) - 1];
                    if (winningTeam.buyPlayer(p.getName(), bid)) {
                        if (p.sellPlayer(winningTeam.getName(), bid)) {
                            cout << p.getName() << " sold to " << winningTeam.getName()
                                 << " for $" << fixed << setprecision(0) << bid << "!\n";
                        }
                    } else {
                        cout << "Insufficient team budget!\n";
                    }
                    break;
                }
            }

            if (!found) {
                cout << "Player ID not found.\n";
            }
        } else if (choice == 3) {
            for (const auto& t : teams) {
                t.showTeam();
            }
        } else if (choice == 4) {
            cout << "Exiting auction system.\n";
            break;
        } else {
            cout << "Invalid option. Try again.\n";
        }
    }

    return 0;
}
