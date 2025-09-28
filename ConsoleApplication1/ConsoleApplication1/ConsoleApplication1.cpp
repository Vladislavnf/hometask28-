#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class DirectoryEntry {
public:
    string companyName;
    string owner;
    string phone;
    string address;
    string activity;

    void input() {
        cout << "Назва фірми: ";
        getline(cin, companyName);
        cout << "Власник: ";
        getline(cin, owner);
        cout << "Телефон: ";
        getline(cin, phone);
        cout << "Адреса: ";
        getline(cin, address);
        cout << "Рід діяльності: ";
        getline(cin, activity);
    }

    void display() const {
        cout << "Назва фірми: " << companyName << endl;
        cout << "Власник: " << owner << endl;
        cout << "Телефон: " << phone << endl;
        cout << "Адреса: " << address << endl;
        cout << "Рід діяльності: " << activity << endl;
        cout << "--------------------------" << endl;
    }

    void saveToFile(ofstream& fout) const {
        fout << companyName << "\n";
        fout << owner << "\n";
        fout << phone << "\n";
        fout << address << "\n";
        fout << activity << "\n";
    }
};

class Directory {
private:
    const string filename = "directory.txt";

public:
    void addEntry() {
        DirectoryEntry entry;
        cin.ignore(); 
        entry.input();
        ofstream fout(filename, ios::app); 
        entry.saveToFile(fout);
        fout.close();
        cout << "Запис додано успішно!" << endl;
    }

    void displayAll() const {
        ifstream fin(filename);
        if (!fin) {
            cout << "Файл пустий або не знайдено." << endl;
            return;
        }
        DirectoryEntry entry;
        while (getline(fin, entry.companyName)) {
            getline(fin, entry.owner);
            getline(fin, entry.phone);
            getline(fin, entry.address);
            getline(fin, entry.activity);
            entry.display();
        }
        fin.close();
    }

    void search(const string& query, int mode) const {
        ifstream fin(filename);
        if (!fin) {
            cout << "Файл пустий або не знайдено." << endl;
            return;
        }

        DirectoryEntry entry;
        bool found = false;
        while (getline(fin, entry.companyName)) {
            getline(fin, entry.owner);
            getline(fin, entry.phone);
            getline(fin, entry.address);
            getline(fin, entry.activity);

            bool match = false;
            switch (mode) {
            case 1: if (entry.companyName.find(query) != string::npos) match = true; break;
            case 2: if (entry.owner.find(query) != string::npos) match = true; break;
            case 3: if (entry.phone.find(query) != string::npos) match = true; break;
            case 4: if (entry.activity.find(query) != string::npos) match = true; break;
            }
            if (match) {
                entry.display();
                found = true;
            }
        }
        if (!found) cout << "Записів не знайдено." << endl;
        fin.close();
    }
};

int main() {
    Directory dir;
    int choice;
    string query;

    do {
        cout << "\n--- Меню Довідника ---\n";
        cout << "1. Додати запис\n";
        cout << "2. Показати всі записи\n";
        cout << "3. Пошук за назвою фірми\n";
        cout << "4. Пошук за власником\n";
        cout << "5. Пошук за телефоном\n";
        cout << "6. Пошук за родом діяльності\n";
        cout << "0. Вихід\n";
        cout << "Вибір: ";
        cin >> choice;

        switch (choice) {
        case 1:
            dir.addEntry();
            break;
        case 2:
            dir.displayAll();
            break;
        case 3:
            cin.ignore();
            cout << "Введіть назву фірми: ";
            getline(cin, query);
            dir.search(query, 1);
            break;
        case 4:
            cin.ignore();
            cout << "Введіть власника: ";
            getline(cin, query);
            dir.search(query, 2);
            break;
        case 5:
            cin.ignore();
            cout << "Введіть телефон: ";
            getline(cin, query);
            dir.search(query, 3);
            break;
        case 6:
            cin.ignore();
            cout << "Введіть рід діяльності: ";
            getline(cin, query);
            dir.search(query, 4);
            break;
        case 0:
            cout << "Вихід з програми." << endl;
            break;
        default:
            cout << "Невірний вибір. Спробуйте ще раз." << endl;
        }
    } while (choice != 0);

    return 0;
}

