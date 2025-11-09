#include <iostream>
#include <fstream>
#include <sstream>
#include <regex>
#include <vector>
#include <map>
#include <string>
#include <ctime>
using namespace std;

class timeLog {
public:
    static void write(string t) {
        ofstream fs("timeLog.txt", ios::app);
        if (!fs.is_open()) {
            return;
        }
        time_t now = time(0);
        char b[26];
        ctime_s(b, sizeof(b), &now);
        string s(b);
        s.pop_back();
        fs << "time: " << s << "--" << t << endl;
    }
};

bool isValidMail(const string& email) {
    const regex pattern("(\\w+)(\\.|_)?(\\w*)@gmail\\.com");
    return regex_match(email, pattern);
}

class User {
private:
    string username;
    string password;
    string mail;
    string personPosition;

public:
    User() {}
    User(string u, string p, string m, string pP = "user") {
        if (u.size() < 3) {
            throw string("Ad 3 herfden boyuk olmalidir!");
        }
        if (p.size() < 6) {
            throw string("Sifre en az 6 herf ola biler");
        }
        if (!isValidMail(m)) {
            throw string("Invalid mail");
        }
        if (pP != "admin" && pP != "user") {
            throw string("Invalid personPosition");
        }
        username = u;
        password = p;
        mail = m;
        personPosition = pP;
    }

    string getUsername() const {
        return username;
    }
    string getPassword() const {
        return password;
    }
    string getMail() const {
        return mail;
    }
    string getPersonPosition() const {
        return personPosition;
    }

    void show() const {
        cout << "Name: " << username << "  Email: " << mail << "  Position: " << personPosition << endl;
    }
};

class UserManager {
public:
    vector<User> users;
    User* active = nullptr;

    UserManager() {
        load();
        if (users.empty()) {
            cout << " admin created.\n";
            signUp("cesur", "cesur205", "cesur@gmail.com", "admin");
        }
    }

    void signUp(string n, string p, string m, string pP = "user") {
        for (const auto& user : users) {
            bool usernameExists = user.getUsername() == n;
            bool emailExists = user.getMail() == m;
            if (usernameExists || emailExists) {
                throw string("Ad ve ya email artiq istifade olunub!");
            }
        }
        users.push_back(User(n, p, m, pP));
        save();
        timeLog::write("Istifadeci qeydiyyati tamamlandi: " + n);
    }

    User* signIn(string n, string p) {
        for (auto& user : users) {
            bool usernameMatch = user.getUsername() == n;
            if (usernameMatch) {
                if (user.getPassword() == p) {
                    active = &user;
                    timeLog::write("Giris ugurlu: " + n);
                    return &user;
                }
                else {
                    throw string("Yalnis sifre");
                }
            }
        }
        throw string("Istifadeci tapilmadi");
    }

    void showAll() {
        for (const auto& user : users) {
            user.show();
        }
    }

    void logOut() {
        if (active) {
            timeLog::write("Istifadeci cixis etdi: " + active->getUsername());
            active = nullptr;
        }
    }

    void save() {
        ofstream fs("users.txt");
        for (const auto& user : users) {
            fs << user.getUsername() << "#" << user.getPassword() << "#" << user.getMail() << "#" << user.getPersonPosition() << endl;
        }
    }

    void load() {
        ifstream fs("users.txt");
        if (!fs.is_open()) {
            return;
        }

        string row;
        while (getline(fs, row)) {
            if (row.empty()) {
                continue;
            }
            stringstream ss(row);
            string name, password, mail, pP;
            getline(ss, name, '#');
            getline(ss, password, '#');
            getline(ss, mail, '#');
            getline(ss, pP, '#');
            users.push_back(User(name, password, mail, pP));
        }
    }
};

struct RecipeItem {
    string name;
    double amount = 0;
};

class Dish {
public:
    string name;
    vector<RecipeItem> ingredients;
    double price;

    Dish(string n = "unknown", double p = 0) {
        name = n;
        price = p;
    }

    void addIngredient(string ingrName, double amt) {
        RecipeItem i;
        i.name = ingrName;
        i.amount = amt;
        ingredients.push_back(i);
    }

    void show() const {
        cout << "Dish: " << name << " (" << price << " AZN)" << endl;
        for (const auto& ingr : ingredients) {
            cout << " - " << ingr.name << ": " << ingr.amount << " kg" << endl;
        }
    }

    string saveLine() const {
        string line = name + "#" + to_string(price) + "#";
        for (const auto& ingr : ingredients) {
            line += ingr.name + "," + to_string(ingr.amount) + ";";
        }
        return line;
    }
};

class Storage {
public:
    struct Item {
        double amount = 0;
        double pricePerKg = 0;
    };

    map<string, Item> stock;
    double budget = 1000;

    void addIngredient(string n, double a, double p) {
        double total = a * p;
        if (budget < total) {
            throw string("Yeteri qeder pul yoxdur");
        }
        budget -= total;
        stock[n].amount += a;
        stock[n].pricePerKg = p;
        timeLog::write("Yaddasha elave edildi: " + n);
        save();
    }

    bool useIngredient(string n, double a) {
        auto it = stock.find(n);
        if (it == stock.end() || it->second.amount < a) {
            return false;
        }
        it->second.amount -= a;
        save();
        return true;
    }

    bool hasIngredient(string n, double a) {
        auto it = stock.find(n);
        if (it == stock.end()) {
            return false;
        }
        return it->second.amount >= a;
    }

    void show() const {
        cout << "\n| STORAGE |\n";
        for (const auto& pair : stock) {
            cout << pair.first << ": " << pair.second.amount << " kg | 1kg = " << pair.second.pricePerKg << " AZN\n";
        }
        cout << "Budce: " << budget << " AZN\n";
    }

    void save() {
        ofstream fs("storage.txt");
        fs << budget << endl;
        for (const auto& pair : stock) {
            fs << pair.first << "#" << pair.second.amount << "#" << pair.second.pricePerKg << endl;
        }
    }

    void load() {
        ifstream fs("storage.txt");
        if (!fs.is_open()) {
            return;
        }
        fs >> budget;
        string row;
        getline(fs, row);
        while (getline(fs, row)) {
            if (row.empty()) {
                continue;
            }
            stringstream ss(row);
            string n, a, p;
            getline(ss, n, '#');
            getline(ss, a, '#');
            getline(ss, p, '#');
            stock[n] = { stod(a), stod(p) };
        }
    }
};

class MenuManager {
public:
    vector<Dish> dishes;

    void addDish(Dish d) {
        dishes.push_back(d);
        save();
        timeLog::write("was added: " + d.name);
    }

    void showMenu() const {
        cout << "\n| MENU |\n";
        for (size_t i = 0; i < dishes.size(); i++) {
            cout << i + 1 << ". ";
            dishes[i].show();
        }
    }

    void save() {
        ofstream fs("menu.txt");
        for (const auto& d : dishes) {
            fs << d.saveLine() << endl;
        }
    }

    void load() {
        ifstream menuFile("menu.txt");
        if (!menuFile.is_open()) {
            return;
        }

        string line;
        while (getline(menuFile, line)) {
            if (line.empty()) {
                continue;
            }

            stringstream ss(line);
            string dishName, priceStr, ingLine;
            getline(ss, dishName, '#');
            getline(ss, priceStr, '#');
            getline(ss, ingLine, '#');

            Dish dish(dishName, stod(priceStr));

            stringstream ingStream(ingLine);
            string item;
            while (getline(ingStream, item, ';')) {
                if (item.empty()) {
                    continue;
                }
                stringstream part(item);
                string name, amountStr;
                getline(part, name, ',');
                getline(part, amountStr, ',');
                dish.addIngredient(name, stod(amountStr));
            }

            dishes.push_back(dish);
        }
    }
};

class orderList {
public:
    vector<Dish> items;

    void add(Dish d) {
        items.push_back(d);
    }

    void show() const {
        double total = 0;
        cout << "\n| Sifarrish: |\n";
        for (const auto& d : items) {
            cout << "- " << d.name << " (" << d.price << " AZN)\n";
            total += d.price;
        }
        cout << "Umumi: " << total << " AZN\n";
    }

    double pay(Storage& storage, string username) {
        double totalPrice = 0;

        for (auto& d : items) {
            bool canPrepare = true;
            for (const auto& ingr : d.ingredients) {
                if (!storage.hasIngredient(ingr.name, ingr.amount)) {
                    cout << "Not enough: " << ingr.name << endl;
                    canPrepare = false;
                    break;
                }
            }

            if (canPrepare) {
                for (auto& ingr : d.ingredients) {
                    storage.useIngredient(ingr.name, ingr.amount);
                }

                totalPrice += d.price;
                storage.budget += d.price;

                ofstream historyFile("history_" + username + ".txt", ios::app);
                time_t now = time(0);
                char timeStr[26];
                ctime_s(timeStr, sizeof(timeStr), &now);
                string formattedTime(timeStr);
                formattedTime.pop_back();

                historyFile << d.name << " - " << d.price << " AZN - " << formattedTime << endl;
            }
        }

        items.clear();
        return totalPrice;
    }
};

int main() {
    UserManager users;
    Storage storage;
    storage.load();
    MenuManager menu;
    menu.load();

    string choice;

    while (true) {
        cout << "\n| MAIN MENU |\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Show Users\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        getline(cin, choice);

        try {
            if (choice == "1") {
                cout << "\n | REGISTER |\n";
                string name, password, email, personPosition;
                cout << "Name: ";
                getline(cin, name);
                cout << "Password: ";
                getline(cin, password);
                cout << "Email: ";
                getline(cin, email);
                cout << "personPosition (admin/user): ";
                getline(cin, personPosition);

                users.signUp(name, password, email, personPosition);
                cout << "Qeydiyat tamamlandi!\n";
            }
            else if (choice == "2") {
                cout << "\n| LOGIN |\n";
                string name, password;
                cout << "Name: "; getline(cin, name);
                cout << "Password: "; getline(cin, password);

                User* activeUser = users.signIn(name, password);

                if (activeUser->getPersonPosition() == "admin") {
                    while (true) {
                        cout << "\n| ADMIN MENU |\n";
                        cout << "1. Show Storage\n";
                        cout << "2. Add Ingredient\n";
                        cout << "3. Add Dish\n";
                        cout << "4. Show Menu\n";
                        cout << "5. Logout\n";
                        cout << "Enter choice: ";
                        string adminChoice; getline(cin, adminChoice);

                        if (adminChoice == "1") {
                            storage.show();
                        }
                        else if (adminChoice == "2") {
                            string ingName;
                            double amount, pricePerKg;
                            cout << "Ingredient name: "; getline(cin, ingName);
                            cout << "Amount (kg): "; cin >> amount;
                            cout << "Price per kg: "; cin >> pricePerKg;
                            cin.ignore();

                            storage.addIngredient(ingName, amount, pricePerKg);
                        }
                        else if (adminChoice == "3") {
                            string dishName;
                            double dishPrice;
                            cout << "Dish name: "; getline(cin, dishName);
                            cout << "Price: "; cin >> dishPrice;
                            cin.ignore();

                            Dish d(dishName, dishPrice);

                            while (true) {
                                string ingName;
                                double ingAmount;
                                cout << "Ingredient (0 to stop): "; getline(cin, ingName);
                                if (ingName == "0") {
                                    break;
                                }
                                cout << "Amount (kg): "; cin >> ingAmount; cin.ignore();
                                d.addIngredient(ingName, ingAmount);
                            }

                            menu.addDish(d);
                        }
                        else if (adminChoice == "4") {
                            menu.showMenu();
                        }
                        else if (adminChoice == "5") {
                            break;
                        }
                    }
                }
                else {
                    orderList cart;

                    while (true) {
                        cout << "\n===== USER MENU =====\n";
                        cout << "1. Show Menu\n";
                        cout << "2. Add to Cart\n";
                        cout << "3. Pay\n";
                        cout << "4. Show Order History\n";
                        cout << "5. Logout\n";
                        cout << "Enter choice: ";
                        string userChoice; getline(cin, userChoice);

                        if (userChoice == "1") {
                            menu.showMenu();
                        }
                        else if (userChoice == "2") {
                            menu.showMenu();
                            cout << "Dish number to add: ";
                            int num; cin >> num; cin.ignore();
                            if (num > 0 && num <= menu.dishes.size()) {
                                cart.add(menu.dishes[num - 1]);
                                cout << menu.dishes[num - 1].name << " added to cart.\n";
                            }
                            else {
                                cout << "Invalid selection.\n";
                            }
                        }
                        else if (userChoice == "3") {
                            cart.show();
                            cout << "Confirm payment: ";
                            string confirm; getline(cin, confirm);
                            if (confirm == "y") {
                                double paid = cart.pay(storage, activeUser->getUsername());
                                cout << "Total paid: " << paid << " AZN\n";
                            }
                        }
                        else if (userChoice == "4") {
                            ifstream history("history_" + activeUser->getUsername() + ".txt");
                            string confirm;
                            cout << "\n--- ORDER HISTORY ---\n";
                            while (getline(history, confirm)) {
                                cout << confirm << endl;
                            }
                        }
                        else if (userChoice == "5") {
                            break;
                        }
                    }
                }
            }
            else if (choice == "3") {
                users.showAll();
            }
            else if (choice == "4") {
                cout << "Exiting program. Goodbye!\n";
                break;
            }
        }
        catch (string e) {
            cout << "Error: " << e << endl;
            timeLog::write("Error: " + e);
        }
    }

    return 0;
}