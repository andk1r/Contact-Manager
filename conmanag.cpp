#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>

using namespace std;

struct Contact {
    int id;
    string firstName;
    string lastName;
    string phone;
    string email;
};

vector<Contact> contacts;
int nextId = 1;

void save() {
    ofstream f("contacts.csv");
    for (auto& c : contacts)
        f << c.id << "," << c.firstName << "," << c.lastName << ","
          << c.phone << "," << c.email << "\n";
}

void load() {
    ifstream f("contacts.csv");
    if (!f.is_open()) return;
    string line;
    while (getline(f, line)) {
        stringstream ss(line);
        string t;
        Contact c;
        getline(ss, t, ','); c.id        = stoi(t);
        getline(ss, t, ','); c.firstName = t;
        getline(ss, t, ','); c.lastName  = t;
        getline(ss, t, ','); c.phone     = t;
        getline(ss, t, ','); c.email     = t;
        contacts.push_back(c);
        if (c.id >= nextId) nextId = c.id + 1;
    }
}

void listAll() {
    if (contacts.empty()) { cout << "Brak kontaktow\n"; return; }
    cout << "\nID  Imie             Nazwisko                 Mail                 Telefon\n";
    cout << string(55, '-') << "\n";
    for (auto& c : contacts)
        cout << c.id << "   " << c.firstName << "\t\t" << c.lastName << "\t\t" << c.email<< "\t\t" << c.phone << "\n";
}

void addContact() {
    Contact c;
    c.id = nextId++;
    cin.ignore();
    cout << "Imie: ";    getline(cin, c.firstName);
    cout << "Nazwisko: "; getline(cin, c.lastName);
    cout << "Telefon: ";  getline(cin, c.phone);
    while (!all_of(c.phone.begin(), c.phone.end(), ::isdigit)) {
        cout << "Zly numer! Tylko cyfry: ";
        getline(cin, c.phone);
    }
    cout << "Email: ";    getline(cin, c.email);
    while (c.email.find('@') == string::npos || c.email.find('.') == string::npos) {
        cout << "Zly email! Wpisz ponownie: ";
        getline(cin, c.email);
    }
    contacts.push_back(c);
    save();
    cout << "Dodano!\n";
}

void searchContact() {
    cin.ignore();
    cout << "Szukaj: ";
    string q; getline(cin, q);
    bool found = false;
    for (auto& c : contacts) {
        if (c.firstName.find(q) != string::npos ||
            c.lastName.find(q)  != string::npos ||
            c.phone.find(q)     != string::npos) {
            cout << c.id << " " << c.firstName << " " << c.lastName << " " << c.phone << "\n";
            found = true;
        }
    }
    if (!found) cout << "Nie znaleziono\n";
}

void deleteContact() {
    cout << "Podaj ID: ";
    int id; cin >> id;
    auto it = find_if(contacts.begin(), contacts.end(),
                      [id](Contact& c){ return c.id == id; });
    if (it == contacts.end()) { cout << "Nie ma takiego ID\n"; return; }
    cout << "Usunac " << it->firstName << " " << it->lastName << "? (t/n): ";
    char ch; cin >> ch;
    if (ch == 't') {
        contacts.erase(it);
        save();
        cout << "Usunieto\n";
    }
}

int main() {
    load();
    cout << "=== Menedzer Kontaktow ===\n";
    while (true) {
        cout << "\n1. Lista\n2. Dodaj\n3. Szukaj\n4. Usun\n0. Wyjscie\n>> ";
        int c; cin >> c;
        if      (c == 1) listAll();
        else if (c == 2) addContact();
        else if (c == 3) searchContact();
        else if (c == 4) deleteContact();
        else if (c == 0) break;
    }
}