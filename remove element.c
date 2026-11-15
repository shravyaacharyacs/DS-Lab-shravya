struct ListNode* removeElements(struct ListNode* head, int val) {
    while (head != NULL && head->val == val) {
        struct ListNode* temp = head;
        head = head->next;
        free(temp);
    }

    struct ListNode* curr = head;
    struct ListNode* prev = NULL;
    while (curr != NULL) {
        if (curr->val == val) {
            prev->next = curr->next; 
            free(curr);
            curr = prev->next;       
        } else {
            prev = curr;             
            curr = curr->next;
        }
    }

    return head; 
}