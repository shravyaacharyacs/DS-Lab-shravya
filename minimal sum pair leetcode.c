#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
};

void insertEnd(struct Node **head, int data)
{
    struct Node *newnode =
        (struct Node *)malloc(sizeof(struct Node));

    newnode->data = data;
    newnode->next = NULL;

    if (*head == NULL)
    {
        newnode->prev = NULL;
        *head = newnode;
        return;
    }

    struct Node *temp = *head;

    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    temp->next = newnode;
    newnode->prev = temp;
}

void display(struct Node *head)
{
    struct Node *temp = head;

    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

void findSum(struct Node **head)
{
    struct Node *temp = *head;
    struct Node *val = NULL;

    int sum = 99999;

    if (temp == NULL || temp->next == NULL)
    {
        printf("Not enough nodes\n");
        return;
    }

    while (temp->next != NULL)
    {
        if (temp->data + temp->next->data < sum)
        {
            sum = temp->data + temp->next->data;
            val = temp;
        }

        temp = temp->next;
    }

    struct Node *newnode =
        (struct Node *)malloc(sizeof(struct Node));

    newnode->data = sum;

    if (val->prev == NULL)
    {
        newnode->prev = NULL;
        newnode->next = val->next->next;

        *head = newnode;

        if (newnode->next != NULL)
        {
            newnode->next->prev = newnode;
        }
    }
    else
    {
        val->prev->next = newnode;

        newnode->next = val->next->next;
        newnode->prev = val->prev;

        if (newnode->next != NULL)
        {
            newnode->next->prev = newnode;
        }
    }

    free(val->next);
    free(val);
}

int main()
{
    struct Node *head = NULL;

    int n, data, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    if (n < 2)
    {
        printf("At least 2 nodes are required\n");
        return 0;
    }

    printf("Enter the data of nodes:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &data);
        insertEnd(&head, data);
    }

    printf("Original list: ");
    display(head);

    findSum(&head);

    printf("List after replacing minimum adjacent pair: ");
    display(head);

    return 0;
}