#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

const int MAXB = 200, MAXM = 50, LIMIT = 3;
enum Role { GUEST = 0, MEMBER = 1, LIBRARIAN = 2 };

//The Records
struct Book {
    int id = 0; string title, author, category; int year = 0; bool available = true;
};
struct Member {
    int id = 0; string name, password; int role = MEMBER; int count = 0; int borrowed[LIMIT];
};

//The Helpers
string lower(string s) { for (char& c : s) c = (char)tolower((unsigned char)c); return s; }
string clean(string s) { for (char& c : s) if (c == '|') c = '/'; return s; }

string readLine(string prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) exit(0);
    size_t a = s.find_first_not_of(" \t\r"), b = s.find_last_not_of(" \t\r");
    return a == string::npos ? "" : s.substr(a, b - a + 1);
}
bool toInt(const string& s, int& v) {
    try { size_t used = 0; v = stoi(s, &used); return used == s.size(); }
    catch (...) { return false; }
}
int readInt(string prompt) {
    int v;
    while (!toInt(readLine(prompt), v)) cout << "Enter a whole number.\n";
    return v;
}
int num(const string& s) { int v = 0; toInt(s, v); return v; }

int split(const string& line, string parts[], int maxParts) {
    int n = 0; string cur;
    for (char c : line) {
        if (c == '|' && n < maxParts - 1) { parts[n++] = cur; cur = ""; }
        else cur += c;
    }
    parts[n++] = cur;
    return n;
}
