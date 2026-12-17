int main() {
    Library lib;
    if (!lib.load()) {
        lib.seed(); lib.save();
        cout << "First run: sample data created. Librarian 1001/admin123, Member 1002/1234\n";
    }
    Member* user = nullptr;
    while (loginScreen(lib, user)) {
        int role = user ? user->role : GUEST, c;
        do {
            clearScreen();
            printMenu(role);
            c = readInt("Choose: ");
            handle(lib, user, role, c);
            if (c != 0) pause();
        } while (c != 0);
    }
    return 0;
}
