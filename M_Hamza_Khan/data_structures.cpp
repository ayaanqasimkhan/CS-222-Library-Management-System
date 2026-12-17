//Stack + Array
struct Action { int type, bookId, memberId; };
class UndoStack {
public:
    Action data[50]; int top = 0;
    void push(Action a) {
        if (top == 50) { for (int i = 1; i < 50; i++) data[i - 1] = data[i]; top--; }
        data[top++] = a;
    }
    bool pop(Action& a) { if (!top) return false; a = data[--top]; return true; }
};

//Stack + Linked List
struct SNode { int value; SNode* next; };
class LinkedStack {
public:
    SNode* top = nullptr;
    void push(int v) { top = new SNode{v, top}; }
    bool pop(int& v) {
        if (!top) return false;
        SNode* n = top;
        v = n->value; top = n->next;
        delete n;
        return true;
    }
};

//Queue + Array
class ArrayQueue {
    int data[MAXB], front = 0, count = 0;
public:
    void enqueue(int v) { if (count < MAXB) { data[(front + count) % MAXB] = v; count++; } }
    bool dequeue(int& v) {
        if (!count) return false;
        v = data[front]; front = (front + 1) % MAXB; count--;
        return true;
    }
};

//The Graph
struct Edge { int to; Edge* next; };

//The Tree
struct CatNode { string name; CatNode *child, *sibling; };
CatNode* findCat(CatNode* n, const string& name) {
    if (!n) return nullptr;
    if (lower(n->name) == lower(name)) return n;
    CatNode* r = findCat(n->child, name);
    return r ? r : findCat(n->sibling, name);
}
