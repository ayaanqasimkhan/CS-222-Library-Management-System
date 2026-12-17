    void giveBack(int mi, int bi, string type) {
        Member& m = members[mi];
        for (int i = 0; i < m.count; i++)
            if (m.borrowed[i] == books[bi].id) {
                for (int j = i; j < m.count - 1; j++) m.borrowed[j] = m.borrowed[j + 1];
                m.count--;
                break;
            }
        books[bi].available = true;
        history.add(type, books[bi].id, m.id);
        serveQueue(bi);
    }
    void borrow(int memberId, int bookId) {
        int mi = memberIndex.get(memberId), bi = bookIndex.get(bookId);
        if (mi < 0 || bi < 0) { cout << "Unknown member or book ID.\n"; return; }
        if (holds(members[mi], bookId)) { cout << "Already holds this book.\n"; return; }
        if (!books[bi].available) { cout << "On loan - you can reserve it.\n"; return; }
        if (members[mi].count >= LIMIT) { cout << "Borrow limit reached.\n"; return; }
        issue(mi, bi, "BORROW");
        undo.push({0, bookId, memberId});
        cout << "Issued '" << books[bi].title << "' to " << members[mi].name << ".\n";
    }
    void giveBackByIds(int memberId, int bookId) {
        int mi = memberIndex.get(memberId), bi = bookIndex.get(bookId);
        if (mi < 0 || bi < 0) { cout << "Unknown member or book ID.\n"; return; }
        if (!holds(members[mi], bookId)) { cout << "That member does not hold this book.\n"; return; }
        giveBack(mi, bi, "RETURN");
        undo.push({1, bookId, memberId});
        cout << "Returned '" << books[bi].title << "'.\n";
    }
    void reserve(int memberId, int bookId) {
        int mi = memberIndex.get(memberId), bi = bookIndex.get(bookId);
        if (mi < 0 || bi < 0) { cout << "Unknown member or book ID.\n"; return; }
        if (books[bi].available) { cout << "Available now - borrow it instead.\n"; return; }
        if (holds(members[mi], bookId) || waitlist[bi].contains(memberId)) { cout << "Already holding or waiting.\n"; return; }
        waitlist[bi].enqueue(memberId);
        history.add("RESERVE", bookId, memberId);
        cout << "Reserved. Queue position " << waitlist[bi].size << ".\n";
    }
    void undoLast() {
        Action a;
        if (!undo.pop(a)) { cout << "Nothing to undo.\n"; return; }
        int mi = memberIndex.get(a.memberId), bi = bookIndex.get(a.bookId);
        if (a.type == 0 && holds(members[mi], a.bookId)) { giveBack(mi, bi, "UNDO-BORROW"); cout << "Loan undone.\n"; }
        else if (a.type == 1 && books[bi].available && members[mi].count < LIMIT) { issue(mi, bi, "UNDO-RETURN"); cout << "Return undone.\n"; }
        else cout << "That action can no longer be undone.\n";
    }
    void showHistory(int memberId) {
        for (HistNode* n = history.tail; n; n = n->prev)
            if (memberId == 0 || n->memberId == memberId)
                cout << "  #" << n->no << " " << n->type << " book " << n->bookId << " member " << n->memberId << "\n";
    }
    void showMyBooks(int memberId) {
        int mi = memberIndex.get(memberId);
        if (mi < 0) { cout << "No such member.\n"; return; }
        cout << members[mi].name << " holds " << members[mi].count << "/" << LIMIT << ":\n";
        for (int i = 0; i < members[mi].count; i++) printBook(books[bookIndex.get(members[mi].borrowed[i])]);
        showHistory(memberId);
    }
    void showQueue(int bookId) {
        int bi = bookIndex.get(bookId);
        if (bi < 0) { cout << "No such book.\n"; return; }
        int pos = 1;
        for (QNode* n = waitlist[bi].head; n; n = n->next) cout << "  " << pos++ << ". member #" << n->value << "\n";
        if (pos == 1) cout << "Nobody is waiting.\n";
    }

    void browseCategory(string name) {
        CatNode* start = findCat(categories, name);
        if (!start) { cout << "Unknown category.\n"; return; }
        for (int i = 0; i < nBooks; i++) if (inCat(start, books[i].category)) printBook(books[i]);
    }
    void showRelated(int bookId) {
        int start = bookIndex.get(bookId);
        if (start < 0) { cout << "No such book.\n"; return; }
        bool seen[MAXB] = {}; int hops[MAXB] = {};
        ArrayQueue q;
        q.enqueue(start); seen[start] = true;
        int u;
        while (q.dequeue(u)) {
            if (u != start) { cout << "  " << hops[u] << " hop(s): "; printBook(books[u]); }
            if (hops[u] == 2) continue;
            for (Edge* e = related[u]; e; e = e->next)
                if (!seen[e->to]) { seen[e->to] = true; hops[e->to] = hops[u] + 1; q.enqueue(e->to); }
        }
    }

    void save() {
        ofstream fb("books.txt"), fm("members.txt"), fh("history.txt"), fw("waitlist.txt");
        for (int i = 0; i < nBooks; i++) {
            Book& b = books[i];
            fb << b.id << "|" << b.title << "|" << b.author << "|" << b.category << "|" << b.year << "\n";
            for (QNode* n = waitlist[i].head; n; n = n->next) fw << b.id << "|" << n->value << "\n";
        }
        for (int i = 0; i < nMembers; i++) {
            Member& m = members[i];
            fm << m.id << "|" << m.name << "|" << m.password << "|" << m.role << "|";
            for (int k = 0; k < m.count; k++) fm << (k ? "," : "") << m.borrowed[k];
            fm << "\n";
        }
        for (HistNode* n = history.head; n; n = n->next)
            fh << n->no << "|" << n->type << "|" << n->bookId << "|" << n->memberId << "\n";
    }
