//The Full Library
class Library {
public:
    Book books[MAXB];       int nBooks = 0;           //array
    Member members[MAXM];   int nMembers = 0;         //array
    HashTable bookIndex, memberIndex;                 //id -> array position
    History history;                                  //doubly linked list
    LinkedQueue waitlist[MAXB];
    UndoStack undo;                                   //array stack
    LinkedStack viewed;                               // inked stack
    Edge* related[MAXB] = {};                         //graph
    CatNode* categories = new CatNode{"Library", nullptr, nullptr};
    int nextBook = 1, nextMember = 1001;

    int addMember(string name, string pw, int role) {
        if (nMembers == MAXM) return -1;
        Member& m = members[nMembers];
        m.id = nextMember++; m.name = clean(name); m.password = clean(pw); m.role = role; m.count = 0;
        memberIndex.put(m.id, nMembers++);
        return m.id;
    }
    Member* login(int id, string pw) {
        int i = memberIndex.get(id);
        return (i >= 0 && members[i].password == pw) ? &members[i] : nullptr;
    }

    void link(int a, int b) {
        if (a == b) return;
        related[a] = new Edge{b, related[a]};
        related[b] = new Edge{a, related[b]};
    }
    int insertBook(Book b) {
        if (nBooks == MAXB) return -1;
        books[nBooks] = b;
        bookIndex.put(b.id, nBooks);
        for (int i = 0; i < nBooks; i++) if (lower(books[i].author) == lower(b.author)) link(i, nBooks);
        if (b.id >= nextBook) nextBook = b.id + 1;
        return nBooks++;
    }
    int addBook(string title, string author, string category, int year) {
        Book b;
        b.id = nextBook; b.title = clean(title); b.author = clean(author); b.category = category; b.year = year;
        return insertBook(b) < 0 ? -1 : b.id;
    }
    void printBook(const Book& b) {
        cout << "#" << b.id << "  " << b.title << " - " << b.author << " (" << b.year << ") ["
             << b.category << "]  " << (b.available ? "Available" : "On loan") << "\n";
    }
    void listSorted(int by, int algo) {
        static Book copy[MAXB];
        for (int i = 0; i < nBooks; i++) copy[i] = books[i];
        if (algo == 1) bubbleSort(copy, nBooks, by);
        else if (algo == 2) insertionSort(copy, nBooks, by);
        else mergeSort(copy, 0, nBooks - 1, by);
        for (int i = 0; i < nBooks; i++) printBook(copy[i]);
    }
    void searchTitle(string key) {
        int found = 0;
        for (int i = 0; i < nBooks; i++)
            if (lower(books[i].title).find(lower(key)) != string::npos) { printBook(books[i]); found++; }
        cout << found << " match(es)\n";
    }
    void findById(int id) {
        int pos = bookIndex.get(id);
        if (pos < 0) { cout << "Not found.\n"; return; }
        printBook(books[pos]);
        viewed.push(id);
        cout << "(hash position " << pos << ", binary search position " << binarySearch(books, 0, nBooks - 1, id) << ")\n";
    }
    void showViewed() {
        int shown = 0;
        for (SNode* n = viewed.top; n && shown < 5; n = n->next, shown++) {
            int pos = bookIndex.get(n->value);
            if (pos >= 0) printBook(books[pos]);
        }
        int x;
        if (shown > 0 && readInt("1 = forget the latest view, 0 = keep: ") == 1) viewed.pop(x);
        if (shown == 0) cout << "(nothing viewed yet)\n";
    }

    bool holds(Member& m, int bookId) {
        for (int i = 0; i < m.count; i++) if (m.borrowed[i] == bookId) return true;
        return false;
    }
    void issue(int mi, int bi, string type) {
        books[bi].available = false;
        members[mi].borrowed[members[mi].count++] = books[bi].id;
        history.add(type, books[bi].id, members[mi].id);
    }
    void serveQueue(int bi) {
        int id;
        while (waitlist[bi].dequeue(id)) {
            int mi = memberIndex.get(id);
            if (mi >= 0 && members[mi].count < LIMIT) {
                issue(mi, bi, "AUTO-ISSUE");
                cout << "Waitlist: book issued to " << members[mi].name << ".\n";
                return;
            }
            cout << "Waitlist: member #" << id << " skipped (limit reached).\n";
        }
    }

    