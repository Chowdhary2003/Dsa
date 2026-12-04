#include <cassert>
#include <vector>

struct ListNode {
    int val;
    ListNode* next;
    explicit ListNode(int value) : val(value), next(nullptr) {}
};

ListNode* swapPairs(ListNode* head) {
    ListNode dummy(0);
    dummy.next = head;
    ListNode* prev = &dummy;

    while (prev->next && prev->next->next) {
        ListNode* first = prev->next;
        ListNode* second = first->next;

        prev->next = second;
        first->next = second->next;
        second->next = first;

        prev = first;
    }

    return dummy.next;
}

ListNode* insertAtBeginning(ListNode* head, int value) {
    ListNode* newNode = new ListNode(value);
    newNode->next = head;
    return newNode;
}

ListNode* insertAtEnd(ListNode* head, int value) {
    ListNode* newNode = new ListNode(value);
    if (!head) return newNode;

    ListNode* current = head;
    while (current->next) current = current->next;
    current->next = newNode;
    return head;
}

void insertAtEnd(ListNode*& head, ListNode*& tail, int value) {
    ListNode* newNode = new ListNode(value);
    if (!head) {
        head = tail = newNode;
        return;
    }

    tail->next = newNode;
    tail = newNode;
}

bool insertAfter(ListNode* previous, int value) {
    if (!previous) return false;

    ListNode* newNode = new ListNode(value);
    newNode->next = previous->next;
    previous->next = newNode;
    return true;
}

std::vector<int> values(ListNode* head) {
    std::vector<int> result;
    for (ListNode* current = head; current; current = current->next) {
        result.push_back(current->val);
    }
    return result;
}

void freeList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    ListNode* pairList = new ListNode(1);
    pairList->next = new ListNode(2);
    pairList->next->next = new ListNode(3);
    pairList = swapPairs(pairList);
    assert((values(pairList) == std::vector<int>{2, 1, 3}));
    freeList(pairList);
    assert(swapPairs(nullptr) == nullptr);

    ListNode* list = nullptr;
    list = insertAtBeginning(list, 2);
    list = insertAtEnd(list, 4);
    assert(insertAfter(list, 3));
    assert(!insertAfter(nullptr, 9));
    assert((values(list) == std::vector<int>{2, 3, 4}));
    freeList(list);

    ListNode* head = nullptr;
    ListNode* tail = nullptr;
    insertAtEnd(head, tail, 5);
    insertAtEnd(head, tail, 6);
    assert((values(head) == std::vector<int>{5, 6}));
    assert(tail && tail->val == 6 && tail->next == nullptr);
    freeList(head);

    return 0;
}
