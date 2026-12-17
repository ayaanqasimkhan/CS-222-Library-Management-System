//ALL the structures
struct HNode { int key, value; HNode* next; };
class HashTable {
    HNode* bucket[101] = {};
    int slot(int key) { return (key % 101 + 101) % 101; }
public:
    void put(int key, int value) {
        for (HNode* n = bucket[slot(key)]; n; n = n->next)
            if (n->key == key) { n->value = value; return; }
        bucket[slot(key)] = new HNode{key, value, bucket[slot(key)]};
    }
    int get(int key) {
        for (HNode* n = bucket[slot(key)]; n; n = n->next) if (n->key == key) return n->value;
        return -1;
    }
};

//Doubly Linked List
struct HistNode { int no; string type; int bookId, memberId; HistNode *prev, *next; };
class History {
public:
    HistNode *head = nullptr, *tail = nullptr; int size = 0;
    void add(string type, int bookId, int memberId) { // O(1)
        HistNode* n = new HistNode{++size, type, bookId, memberId, tail, nullptr};
        if (tail) tail->next = n; else head = n;
        tail = n;
    }
};

//Linked List + Queue
struct QNode { int value; QNode* next; };
class LinkedQueue {
public:
    QNode *head = nullptr, *tail = nullptr; int size = 0;
    void enqueue(int v) {
        QNode* n = new QNode{v, nullptr};
        if (tail) tail->next = n; else head = n;
        tail = n; size++;
    }
    bool dequeue(int& v) {
        if (!head) return false;
        QNode* n = head;
        v = n->value; head = n->next;
        if (!head) tail = nullptr;
        delete n; size--;
        return true;
    }
    bool contains(int v) {
        for (QNode* n = head; n; n = n->next) if (n->value == v) return true;
        return false;
    }
};
