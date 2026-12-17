void addCat(CatNode* root, const string& parent, const string& name) {   // O(c)
    CatNode* p = findCat(root, parent);
    if (!p || findCat(root, name)) return;
    CatNode* n = new CatNode{name, nullptr, nullptr};
    if (!p->child) { p->child = n; return; }
    CatNode* last = p->child;
    while (last->sibling) last = last->sibling;
    last->sibling = n;
}
bool inCat(CatNode* n, const string& name) {          // RECURSION
    if (!n) return false;
    if (lower(n->name) == lower(name)) return true;
    for (CatNode* c = n->child; c; c = c->sibling) if (inCat(c, name)) return true;
    return false;
}
void printCats(CatNode* n, int depth) {
    if (!n) return;
    cout << string(depth * 3, ' ') << "- " << n->name << "\n";
    printCats(n->child, depth + 1);
    printCats(n->sibling, depth);
}

//ALL the sorting and searchinf
bool before(const Book& a, const Book& b, int by) {
    if (by == 1) return a.id < b.id;
    if (by == 2) return lower(a.title) < lower(b.title);
    return a.year < b.year;
}
void bubbleSort(Book a[], int n, int by) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
            if (before(a[j + 1], a[j], by)) { Book t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; swapped = true; }
        if (!swapped) break;
    }
}
void insertionSort(Book a[], int n, int by) {
    for (int i = 1; i < n; i++) {
        Book key = a[i];
        int j = i - 1;
        while (j >= 0 && before(key, a[j], by)) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}
void mergeSort(Book a[], int lo, int hi, int by) {
    static Book tmp[MAXB];
    if (lo >= hi) return;
    int mid = (lo + hi) / 2;
    mergeSort(a, lo, mid, by);
    mergeSort(a, mid + 1, hi, by);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) tmp[k++] = before(a[j], a[i], by) ? a[j++] : a[i++];
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= hi) tmp[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = tmp[k];
}