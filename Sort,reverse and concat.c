
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

typedef struct node NODE;

NODE* createNode(int data)
{
    NODE *newnode = (NODE*)malloc(sizeof(NODE));

    newnode->data = data;
    newnode->next = NULL;

    return newnode;
}

NODE* insert(NODE *head, int data)
{
    NODE *newnode = createNode(data);

    if(head == NULL)
        return newnode;

    NODE *temp = head;

    while(temp->next != NULL)
        temp = temp->next;

    temp->next = newnode;

    return head;
}

void display(NODE *head)
{
    NODE *temp = head;

    while(temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

void sort(NODE *head)
{
    NODE *i, *j;
    int temp;

    for(i = head; i != NULL; i = i->next)
    {
        for(j = i->next; j != NULL; j = j->next)
        {
            if(i->data > j->data)
            {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }
}

NODE* reverse(NODE *head)
{
    NODE *prev = NULL;
    NODE *current = head;
    NODE *next = NULL;

    while(current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }

    return prev;
}

NODE* concatenate(NODE *head1, NODE *head2)
{
    if(head1 == NULL)
        return head2;

    NODE *temp = head1;

    while(temp->next != NULL)
        temp = temp->next;

    temp->next = head2;

    return head1;
}

int main()
{
    NODE *head1 = NULL, *head2 = NULL;

    int n, m, x, i;

    printf("Enter number of nodes in first list: ");
    scanf("%d", &n);

    printf("Enter elements of first list:\n");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &x);
        head1 = insert(head1, x);
    }

    printf("\nFirst List: ");
    display(head1);

    sort(head1);
    printf("\nSorted List: ");
    display(head1);

    head1 = reverse(head1);
    printf("\nReversed List: ");
    display(head1);

    printf("\nEnter number of nodes in second list: ");
    scanf("%d", &m);

    printf("Enter elements of second list:\n");

    for(i = 0; i < m; i++)
    {
        scanf("%d", &x);
        head2 = insert(head2, x);
    }

    printf("\nSecond List: ");
    display(head2);

    head1 = concatenate(head1, head2);

    printf("\nConcatenated List: ");
    display(head1);

    return 0;
}
