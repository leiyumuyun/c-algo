/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    struct ListNode *p1,*p2,*head,*p;
    head=(struct ListNode *)malloc(sizeof(struct ListNode));
    head->next=NULL;p=head;
    p1=l1;p2=l2;
    int carry=0,num;
    while(p1!=NULL&&p2!=NULL){
        num=(p1->val+p2->val+carry)%10;
        carry=(p1->val+p2->val+carry)/10;
        struct ListNode *newnode=(struct ListNode *)malloc(sizeof(struct ListNode));
        newnode->val=num;newnode->next =NULL;
        p->next=newnode;p=p->next;
        p1=p1->next;p2=p2->next;
    }
    while(p1!=NULL){
        num=(p1->val+carry)%10;
        carry=(p1->val+carry)/10;
        struct ListNode *newnode=(struct ListNode *)malloc(sizeof(struct ListNode));
        newnode->val=num;newnode->next =NULL;
        p->next=newnode;p=p->next;
        p1=p1->next;
    }
    while(p2!=NULL){
        num=(p2->val+carry)%10;
        carry=(p2->val+carry)/10;
        struct ListNode *newnode=(struct ListNode *)malloc(sizeof(struct ListNode));
        newnode->val=num;newnode->next =NULL;
        p->next=newnode;p=p->next;
        p2=p2->next;
    }
    if(p1==NULL&&p2==NULL&&carry==1){
        num=1;
        struct ListNode *newnode=(struct ListNode *)malloc(sizeof(struct ListNode));
        newnode->val=num;newnode->next =NULL;
        p->next=newnode;p=p->next;
    }
    return head->next;
}
