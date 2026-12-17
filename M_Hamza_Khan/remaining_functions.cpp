void loadBooks() {
        ifstream f("books.txt");
        string line, p[5];
        while (getline(f, line)) {
            if (split(line, p, 5) != 5) continue;
            Book b;
            b.id = num(p[0]); b.title = p[1]; b.author = p[2]; b.category = p[3]; b.year = num(p[4]);
            insertBook(b);
        }
    }
    void loadMembers() {
        ifstream f("members.txt");
        string line, p[5];
        while (getline(f, line) && nMembers < MAXM) {
            if (split(line, p, 5) != 5) continue;
            Member& m = members[nMembers];
            m.id = num(p[0]); m.name = p[1]; m.password = p[2]; m.role = num(p[3]); m.count = 0;
            string cur;
            for (char c : p[4] + ",") {
                if (c != ',') cur += c;
                else { if (!cur.empty() && m.count < LIMIT) m.borrowed[m.count++] = num(cur); cur = ""; }
            }
            memberIndex.put(m.id, nMembers++);
            if (m.id >= nextMember) nextMember = m.id + 1;
        }
    }
    void loadRest() {
        string line, p[4];
        ifstream fh("history.txt");
        while (getline(fh, line)) if (split(line, p, 4) == 4) history.add(p[1], num(p[2]), num(p[3]));
        ifstream fw("waitlist.txt");
        while (getline(fw, line)) {
            int bi = split(line, p, 2) == 2 ? bookIndex.get(num(p[0])) : -1;
            if (bi >= 0) waitlist[bi].enqueue(num(p[1]));
        }
        for (int i = 0; i < nMembers; i++)
            for (int k = 0; k < members[i].count; k++) {
                int bi = bookIndex.get(members[i].borrowed[k]);
                if (bi >= 0) books[bi].available = false;
            }
    }
    bool load() {
        ifstream f("books.txt");
        if (!f) return false;
        loadBooks(); loadMembers(); loadRest();
        seedCategories();
        return true;
    }

    void seedCategories() {
        addCat(categories, "Library", "Science");     addCat(categories, "Science", "Computer Science");
        addCat(categories, "Computer Science", "Algorithms");
        addCat(categories, "Library", "Literature");  addCat(categories, "Literature", "Fiction");
        addCat(categories, "Library", "History");
    }
    void seed() {
        seedCategories();
        addMember("Admin", "admin123", LIBRARIAN);
        addMember("Ali Khan", "1234", MEMBER);
        addBook("Introduction to Algorithms", "Thomas Cormen", "Algorithms", 2009);
        addBook("Algorithms Unlocked", "Thomas Cormen", "Algorithms", 2013);
        addBook("The C++ Programming Language", "Bjarne Stroustrup", "Computer Science", 2013);
        addBook("Clean Code", "Robert Martin", "Computer Science", 2008);
        addBook("1984", "George Orwell", "Fiction", 1949);
        addBook("Animal Farm", "George Orwell", "Fiction", 1945);
        addBook("Guns, Germs, and Steel", "Jared Diamond", "History", 1997);
        link(0, 2); link(2, 3);
    }
};
