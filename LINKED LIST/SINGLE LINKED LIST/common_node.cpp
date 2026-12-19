
#include <iostream>
using std::cout;
using std::endl;

class ListNode {
public:
    int val;
    ListNode* next;

    ListNode(int x) {
        val = x;
        next = nullptr;
    }
};

class Solution {
public:
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {

        ListNode* p1 = headA;
        ListNode* p2 = headB;

        while (p1 != p2) {

            p1 = (p1 == nullptr) ? headB : p1->next;
            p2 = (p2 == nullptr) ? headA : p2->next;

        }

        return p1;
    }
};

int main() {

    // Creating first linked list
    ListNode* headA = new ListNode(4);
    headA->next = new ListNode(1);

    // Creating second linked list
    ListNode* headB = new ListNode(5);
    headB->next = new ListNode(6);
    headB->next->next = new ListNode(2);

    // Creating common linked list
    ListNode* common = new ListNode(8);
    common->next = new ListNode(10);

    // Connecting both lists to common node
    headA->next->next = common;
    headB->next->next->next = common;

    Solution obj;

    ListNode* intersection = obj.getIntersectionNode(headA, headB);

    if (intersection != nullptr) {
        cout << "Intersection found at node: "
             << intersection->val << endl;
    }
    else {
        cout << "No intersection found." << endl;
    }

    return 0;
}
