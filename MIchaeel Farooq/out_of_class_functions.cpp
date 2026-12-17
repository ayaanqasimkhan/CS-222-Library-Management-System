void memberAction(Library& lib, Member* user, int role, int c) {
    if (!allow(role, MEMBER)) return;
    int m = whichMember(user, role);
    if (c == 10) { lib.showMyBooks(m); return; }
    int b = readInt("Book ID: ");
    if (c == 7) lib.borrow(m, b);
    else if (c == 8) lib.giveBackByIds(m, b);
    else lib.reserve(m, b);
}
void addBookMenu(Library& lib) {
    string title = readLine("Title: "), author = readLine("Author: ");
    printCats(lib.categories, 0);
    CatNode* cat = findCat(lib.categories, readLine("Category (from the tree): "));
    int year = readInt("Year: ");
    if (title.empty() || author.empty() || !cat) { cout << "Title, author and a valid category are required.\n"; return; }
    int id = lib.addBook(title, author, cat->name, year);
    if (id < 0) cout << "Library is full.\n"; else cout << "Added book #" << id << ".\n";
}
void librarianAction(Library& lib, int role, int c) {
    if (!allow(role, LIBRARIAN)) return;
    if (c == 11) addBookMenu(lib);
    else if (c == 12) {
        string name = readLine("Full name: "), pw = readLine("Password: ");
        int id = (name.empty() || pw.empty()) ? -1 : lib.addMember(name, pw, MEMBER);
        if (id < 0) cout << "Name and password are required.\n"; else cout << "Registered. Member ID " << id << "\n";
    }
    else if (c == 13) lib.showQueue(readInt("Book ID: "));
    else if (c == 14) lib.undoLast();
    else lib.showHistory(0);
}
void handle(Library& lib, Member* user, int role, int c) {
    if (c == 0) cout << "Logged out.\n";
    else if (c >= 1 && c <= 6) browseAction(lib, c);
    else if (c >= 7 && c <= 10) memberAction(lib, user, role, c);
    else if (c >= 11 && c <= 15) librarianAction(lib, role, c);
    else if (c == 16) { clearScreen(); showDemoLogins(); }
    else cout << "Invalid option.\n";
    if (c >= 7 && c <= 15) lib.save();
}
bool loginScreen(Library& lib, Member*& user) {
    while (true) {
        clearScreen(); showDemoLogins();
        int c = readInt("\n1 Login  2 Guest  0 Exit: ");
        if (c == 0) return false;
        if (c == 2) { user = nullptr; return true; }
        if (c == 1) {
            int id = readInt("Member ID: ");
            string pw = readLine("Password: ");
            user = lib.login(id, pw);
            if (user) return true;
            cout << "Wrong ID or password.\n";
            pause();
        }
    }
}