#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>

using namespace std;

// ANSI Colors for TUI
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ---------------------------------------------------------
// 1. CONTENT SYSTEM
// ---------------------------------------------------------
class Content {
protected:
    char title[100];
    bool isPremium;
public:
    Content(const char* t, bool p) {
        strcpy(title, t);
        isPremium = p;
    }
    virtual void play() = 0;
    
    char* getTitle() { return title; }
    bool isPremiumContent() { return isPremium; }
    virtual ~Content() {}
};

class Movie : public Content {
public:
    Movie(const char* t, bool p) : Content(t, p) {}
    void play() {
        cout << CYAN << BOLD << "\n[!] Now Playing MOVIE: " << title << RESET << "\n";
    }
};

class Series : public Content {
public:
    Series(const char* t, bool p) : Content(t, p) {}
    void play() {
        cout << MAGENTA << BOLD << "\n[!] Now Playing SERIES (S1:E1): " << title << RESET << "\n";
    }
};

// ---------------------------------------------------------
// 2. USER TYPES & POLYMORPHISM
// ---------------------------------------------------------
class User {
protected:
    char username[50];
public:
    User(const char* uname) {
        strcpy(username, uname);
    }
    char* getUsername() { return username; }
    virtual void accessContent(Content* c) = 0;
    virtual ~User() {}
};

class FreeUser : public User {
public:
    FreeUser(const char* uname) : User(uname) {}
    void accessContent(Content* c) {
        if (c->isPremiumContent()) {
            cout << RED << "\n[BLOCK] Access Denied! '" << c->getTitle() << "' is Premium Content.\n";
            cout << "Please upgrade your plan to watch this.\n" << RESET;
        } else {
            c->play();
        }
    }
};

class PremiumUser : public User {
public:
    PremiumUser(const char* uname) : User(uname) {}
    void accessContent(Content* c) {
        // Premium users have full access to everything
        c->play();
    }
};

// ---------------------------------------------------------
// 3. OTT PLATFORMS & OOP REFACTOR
// ---------------------------------------------------------
class OTT {
protected:
    char name[20];
public:
    OTT(const char* n) { strcpy(name, n); }
    virtual void showPlans() = 0;
    virtual bool selectPlan(int choice, char* outPlan) = 0;
    char* getName() { return name; }
    virtual ~OTT() {}
};

class Netflix : public OTT {
public:
    Netflix() : OTT("Netflix") {}
    void showPlans() {
        cout << RED << BOLD << "\n=== NETFLIX PLANS ===\n" << RESET;
        cout << "1. Basic (Free)\n2. Premium (Rs. 499)\n";
    }
    bool selectPlan(int choice, char* outPlan) {
        if (choice == 1) { strcpy(outPlan, "Basic"); return true; }
        if (choice == 2) { strcpy(outPlan, "Premium"); return true; }
        return false;
    }
};

class Prime : public OTT {
public:
    Prime() : OTT("Prime Video") {}
    void showPlans() {
        cout << BLUE << BOLD << "\n=== PRIME PLANS ===\n" << RESET;
        cout << "1. Monthly (Free)\n2. Yearly (Rs. 999)\n";
    }
    bool selectPlan(int choice, char* outPlan) {
        if (choice == 1) { strcpy(outPlan, "Monthly"); return true; }
        if (choice == 2) { strcpy(outPlan, "Yearly"); return true; }
        return false;
    }
};

class Hotstar : public OTT {
public:
    Hotstar() : OTT("Hotstar") {}
    void showPlans() {
        cout << GREEN << BOLD << "\n=== HOTSTAR PLANS ===\n" << RESET;
        cout << "1. Mobile (Free)\n2. Super (Rs. 299)\n";
    }
    bool selectPlan(int choice, char* outPlan) {
        if (choice == 1) { strcpy(outPlan, "Mobile"); return true; }
        if (choice == 2) { strcpy(outPlan, "Super"); return true; }
        return false;
    }
};

// ---------------------------------------------------------
// 4. SYSTEMS (Auth, Subscription, History, Ratings, Recs)
// ---------------------------------------------------------
class AuthManager {
public:
    void registerUser() {
        char username[50], password[50];
        cout << YELLOW << "\n--- REGISTRATION ---\n" << RESET;
        cout << "Enter username: ";  cin >> username;
        cout << "Enter password: ";  cin >> password;

        FILE *fp = fopen("users.txt", "a");
        if (fp) {
            fprintf(fp, "%s %s\n", username, password);
            fclose(fp);
            cout << GREEN << "Registration successful!\n" << RESET;
        } else {
            cout << RED << "Error opening file.\n" << RESET;
        }
    }

    bool loginUser(char* loggedUser) {
        char uname[50], pass[50], line[120], fileUser[50], filePass[50];
        cout << YELLOW << "\n--- LOGIN ---\n" << RESET;
        cout << "Enter username: "; cin >> uname;
        cout << "Enter password: "; cin >> pass;

        FILE *fp = fopen("users.txt", "r");
        if (!fp) {
            cout << RED << "No users registered yet.\n" << RESET;
            return false;
        }

        while (fgets(line, sizeof(line), fp)) {
            sscanf(line, "%s %s", fileUser, filePass);
            if (strcmp(uname, fileUser) == 0 && strcmp(pass, filePass) == 0) {
                strcpy(loggedUser, uname);
                fclose(fp);
                return true;
            }
        }
        fclose(fp);
        cout << RED << "Invalid credentials.\n" << RESET;
        return false;
    }
};

class SubscriptionManager {
public:
    void saveSubscription(char* user, char* ott, char* plan) {
        FILE *fp = fopen("subscriptions.txt", "a");
        if (fp) {
            fprintf(fp, "%s | %s | %s\n", user, ott, plan);
            fclose(fp);
            cout << GREEN << "Subscription applied successfully.\n" << RESET;
        }
    }

    bool isPremium(char* user) {
        FILE *fp = fopen("subscriptions.txt", "r");
        if (!fp) return false;
        char line[150];
        while (fgets(line, sizeof(line), fp)) {
            if (strstr(line, user) == line) { // found user
                if (strstr(line, "Premium") || strstr(line, "Yearly") || strstr(line, "Super")) {
                    fclose(fp);
                    return true;
                }
            }
        }
        fclose(fp);
        return false;
    }
};

class WatchHistory {
public:
    static void save(char* user, char* title) {
        FILE* fp = fopen("history.txt", "a");
        if (fp) {
            fprintf(fp, "%s | %s\n", user, title);
            fclose(fp);
        }
    }
};

class RatingSystem {
public:
    static void rate(char* user, char* title) {
        int rating = 0;
        while(rating < 1 || rating > 5) {
            cout << YELLOW << "Rate the show out of 5 (1-5): " << RESET;
            cin >> rating;
            if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); rating = 0; }
        }
        FILE* fp = fopen("ratings.txt", "a");
        if (fp) {
            fprintf(fp, "%s | %s | %d/5\n", user, title, rating);
            fclose(fp);
        }
        cout << GREEN << "Thank you for rating!\n" << RESET;
    }
};

class RecommendationEngine {
public:
    static void suggest(char* user) {
        FILE* fp = fopen("history.txt", "r");
        if (!fp) return;
        
        char line[200];
        bool watchedSomething = false;
        while(fgets(line, sizeof(line), fp)) {
            if(strstr(line, user) == line) {
                watchedSomething = true;
                break;
            }
        }
        fclose(fp);

        cout << CYAN << BOLD << "\n[MACHINE LEARNING ENGINE]" << RESET << "\n";
        if(watchedSomething) {
            cout << "-> Based on your watch history, we recommend: " << YELLOW << "'Action Thrillers & Drama'\n" << RESET;
        } else {
            cout << "-> Watch some content to get personalized recommendations!\n";
        }
    }
};

// ---------------------------------------------------------
// ENTRY POINT & HELPERS
// ---------------------------------------------------------
int getNumber() {
    int x;
    cin >> x;
    while (cin.fail()) {
        cin.clear(); cin.ignore(1000, '\n');
        cout << RED << "Invalid input. Enter a number: " << RESET;
        cin >> x;
    }
    return x;
}

void pressEnterToContinue() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

int main() {
    AuthManager am;
    SubscriptionManager sm;
    
    // Seed Content Catalog
    Content* catalog[5];
    catalog[0] = new Movie("Inception (Sci-Fi, Action)", true);     // Premium
    catalog[1] = new Movie("The Open Road (Documentary)", false);   // Free
    catalog[2] = new Series("Breaking Bad (Drama)", true);          // Premium
    catalog[3] = new Series("The Office (Comedy)", false);          // Free
    catalog[4] = new Movie("Batman: The Dark Knight", true);        // Premium

    int choice;
    do {
        clearScreen();
        cout << YELLOW << BOLD << "\n===============================" << RESET;
        cout << CYAN   << BOLD << "\n      NEXT-GEN OTT PLATFORM    " << RESET;
        cout << YELLOW << BOLD << "\n===============================\n" << RESET;
        cout << "1. Register\n2. Login\n3. Exit\n";
        cout << "Enter choice: ";
        choice = getNumber();

        if (choice == 1) {
            am.registerUser();
            pressEnterToContinue();
        } 
        else if (choice == 2) {
            char loggedIn[50];
            if (am.loginUser(loggedIn)) {
                // Determine User Privilege based on Subscriptions
                User* activeUser;
                if (sm.isPremium(loggedIn)) {
                    activeUser = new PremiumUser(loggedIn);
                } else {
                    activeUser = new FreeUser(loggedIn);
                }

                int innerChoice;
                do {
                    clearScreen();
                    cout << YELLOW << "\n=== DASHBOARD ===" << RESET << "\n";
                    cout << "Welcome, " << BOLD << loggedIn << RESET << " | Role: " 
                         << (sm.isPremium(loggedIn) ? "\033[33m[PREMIUM]\033[0m" : "\033[37m[FREE]\033[0m") << "\n\n";

                    RecommendationEngine::suggest(loggedIn);
                    cout << "\n1. Select Subscriptions (Netflix, Prime, Hotstar)\n";
                    cout << "2. Watch Content\n";
                    cout << "3. Logout\n";
                    cout << "Enter choice: ";
                    innerChoice = getNumber();

                    if (innerChoice == 1) {
                        clearScreen();
                        cout << "Choose Platform:\n1. Netflix\n2. Prime\n3. Hotstar\nChoice: ";
                        int pChoice = getNumber();
                        OTT* p = NULL;
                        if(pChoice == 1) p = new Netflix();
                        else if(pChoice == 2) p = new Prime();
                        else if(pChoice == 3) p = new Hotstar();
                        else {
                            cout << RED << "Invalid platform.\n" << RESET;
                        }

                        if(p != NULL) {
                            p->showPlans();
                            cout << "Enter plan number: ";
                            int planChoice = getNumber();
                            char planName[30];
                            if(p->selectPlan(planChoice, planName)) {
                                sm.saveSubscription(loggedIn, p->getName(), planName);
                                // Upgrade session if required
                                if(!sm.isPremium(loggedIn) && sm.isPremium(loggedIn)) {
                                    delete activeUser;
                                    activeUser = new PremiumUser(loggedIn);
                                    cout << GREEN << BOLD << "\n[!] ACCOUNT UPGRADED TO PREMIUM!\n" << RESET;
                                }
                            } else {
                                cout << RED << "Invalid Plan.\n" << RESET;
                            }
                            delete p;
                        }
                        pressEnterToContinue();
                    }
                    else if (innerChoice == 2) {
                        clearScreen();
                        cout << CYAN << BOLD << "\n=== CONTENT CATALOG ===\n" << RESET;
                        for(int i=0; i<5; i++) {
                            cout << i+1 << ". " << catalog[i]->getTitle();
                            if(catalog[i]->isPremiumContent()) cout << RED << " [Premium]" << RESET;
                            else cout << GREEN << " [Free]" << RESET;
                            cout << "\n";
                        }
                        cout << "6. Back\nSelect content to watch: ";
                        int wChoice = getNumber();
                        if (wChoice >= 1 && wChoice <= 5) {
                            Content* selectedContent = catalog[wChoice-1];
                            
                            // Check if this user can actually play this content using polymorphism
                            if(!selectedContent->isPremiumContent() || sm.isPremium(loggedIn)) {
                                activeUser->accessContent(selectedContent);
                                WatchHistory::save(loggedIn, selectedContent->getTitle());
                                RatingSystem::rate(loggedIn, selectedContent->getTitle());
                            } else {
                                // Will trigger FreeUser rejection
                                activeUser->accessContent(selectedContent); 
                            }
                        }
                        pressEnterToContinue();
                    }
                } while (innerChoice != 3);
                
                delete activeUser;
            } else {
                pressEnterToContinue();
            }
        }
    } while (choice != 3);

    // Memory Cleanup
    for(int i=0; i<5; i++) delete catalog[i];

    cout << CYAN << "Thank you for using the OTT platform.\n" << RESET;
    return 0;
}
