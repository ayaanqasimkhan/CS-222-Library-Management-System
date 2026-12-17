bool allow(int role, int needed) {
    if (role >= needed) return true;
    cout << "Access denied: " << (needed == LIBRARIAN ? "librarians only." : "please log in as a member.") << "\n";
    return false;
}
int whichMember(Member* user, int role) {
    return role == MEMBER ? user->id : readInt("Member ID: ");
}
void showDemoLogins() {
    cout << "---------- SET IDS for now ----------\n"
         << " Librarian : ID 1001   password admin123\n"
         << " Member    : ID 1002   password 1234\n"
         << "-----------------------------------------------------------------\n";
}
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}
void pause() {
    readLine("\nPress Enter to continue...");
}
void printMenu(int role) {
    cout << "\n 1 List/sort  2 Search title  3 Find by ID  4 Categories  5 Related books  6 Recently viewed\n";
    if (role >= MEMBER)    cout << " 7 Borrow  8 Return  9 Reserve  10 My books & history\n";
    if (role >= LIBRARIAN) cout << " 11 Add book  12 Register member  13 View queue  14 Undo  15 Full history\n";
    cout << " 16 Clear screen  0 Logout\n";
}
void browseAction(Library& lib, int c) {
    if (c == 1) {
        int by = readInt("Sort by 1.ID 2.Title 3.Year: "), algo = readInt("1.Bubble 2.Insertion 3.Merge: ");
        if (by >= 1 && by <= 3 && algo >= 1 && algo <= 3) lib.listSorted(by, algo); else cout << "Invalid choice.\n";
    }
    else if (c == 2) lib.searchTitle(readLine("Title contains: "));
    else if (c == 3) lib.findById(readInt("Book ID: "));
    else if (c == 4) { printCats(lib.categories, 0); lib.browseCategory(readLine("Browse category: ")); }
    else if (c == 5) lib.showRelated(readInt("Book ID: "));
    else lib.showViewed();
}
