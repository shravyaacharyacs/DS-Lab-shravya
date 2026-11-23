
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev;
    struct node *next;
};

typedef struct node NODE;

NODE* createNode(int data)
{
    NODE *newnode = (NODE*)malloc(sizeof(NODE));

    newnode->data = data;
    newnode->prev = NULL;
    newnode->next = NULL;

    return newnode;
}

NODE* insertEnd(NODE *head, int data)
{
    NODE *newnode = createNode(data);

    if(head == NULL)
        return newnode;

    NODE *temp = head;

    while(temp->next != NULL)
        temp = temp->next;

    temp->next = newnode;
    newnode->prev = temp;

    return head;
}

NODE* insertLeft(NODE *head, int key, int data)
{
    NODE *temp = head;

    while(temp != NULL && temp->data != key)
        temp = temp->next;

    if(temp == NULL)
    {
        printf("Node not found\n");
        return head;
    }

    NODE *newnode = createNode(data);

    newnode->next = temp;
    newnode->prev = temp->prev;

    if(temp->prev != NULL)
        temp->prev->next = newnode;
    else
        head = newnode;

    temp->prev = newnode;

    return head;
}

NODE* deleteNode(NODE *head, int key)
{
    NODE *temp = head;

    while(temp != NULL && temp->data != key)
        temp = temp->next;

    if(temp == NULL)
    {
        printf("Node not found\n");
        return head;
    }

    if(temp->prev != NULL)
        temp->prev->next = temp->next;
    else
        head = temp->next;

    if(temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);

    return head;
}

void display(NODE *head)
{
    NODE *temp = head;

    printf("NULL <-> ");

    while(temp != NULL)
    {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main()
{
    NODE *head = NULL;

    int n, x, key, data, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &x);
        head = insertEnd(head, x);
    }

    printf("\nOriginal List:\n");
    display(head);

    printf("\nEnter value before which to insert: ");
    scanf("%d", &key);

    printf("Enter new node value: ");
    scanf("%d", &data);

    head = insertLeft(head, key, data);

    printf("\nAfter Insertion:\n");
    display(head);

    printf("\nEnter value to delete: ");
    scanf("%d", &key);

    head = deleteNode(head, key);

    printf("\nAfter Deletion:\n");
    display(head);

    return 0;
}
