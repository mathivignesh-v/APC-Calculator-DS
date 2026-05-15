#include "apc.h"

// Insert at beginning
int insert_first(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (!new)
        return FAILURE;

    new->data = data;
    new->prev = NULL;
    new->next = *head;

    if (*head != NULL)
        (*head)->prev = new;
    else
        *tail = new;

    *head = new;
    return SUCCESS;
}
// Insert at end
int insert_last(node **head, node **tail, int data)
{
    node *new = malloc(sizeof(node));
    if (!new)
        return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail != NULL)
        (*tail)->next = new;
    else
        *head = new;

    *tail = new;
    return SUCCESS;
}
// Delete entire list
int delete_list(node **head, node **tail)
{
    node *temp = *head;

    while (temp)
    {
        node *next = temp->next;
        free(temp);
        temp = next;
    }

    *head = NULL;
    *tail = NULL;
    return SUCCESS;
}
// Print list
void print_list(node *head)
{
    if (head == NULL)
    {
        printf("0");
        return;
    }

    while (head)
    {
        printf("%d", head->data);
        head = head->next;
    }
}
// Create list from string
void create_list(char *opr, node **head, node **tail)
{
    for (int i = 0; opr[i] != '\0'; i++)
    {
        if (opr[i] >= '0' && opr[i] <= '9')
        {
            insert_last(head, tail, opr[i] - '0');
        }
    }
}
// Get length of list
int list_len(node *head)
{
    int count = 0;

    while (head)
    {
        count++;
        head = head->next;
    }

    return count;
}
// Compare two numbers (lists)
int compare_list(node *head1, node *head2)
{
    int len1 = list_len(head1);
    int len2 = list_len(head2);

    if (len1 > len2)
        return OPERAND1;
    else if (len2 > len1)
        return OPERAND2;

    while (head1 && head2)
    {
        if (head1->data > head2->data)
            return OPERAND1;
        else if (head2->data > head1->data)
            return OPERAND2;

        head1 = head1->next;
        head2 = head2->next;
    }

    return SAME;
}
// Remove leading zeros
void remove_pre_zeros(node **head)
{
    if (*head == NULL)
        return;

    while ((*head)->data == 0 && (*head)->next != NULL)
    {
        node *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}
// Command line validation
// Command line validation
int cla_validation(int argc, char *argv[])
{
    if (argc != 4)
        return FAILURE;

    // Validate operator
    if (!(argv[2][0] == '+' ||
          argv[2][0] == '-' ||
          argv[2][0] == 'x' ||
          argv[2][0] == 'X' ||
          argv[2][0] == '/'))
    {
        return FAILURE;
    }

    // Validate operand 1 (allow optional leading '-')
    int start1 = (argv[1][0] == '-') ? 1 : 0;
    if (argv[1][start1] == '\0') return FAILURE; // Fail if it's just a "-"

    for (int i = start1; argv[1][i]; i++)
    {
        if (argv[1][i] < '0' || argv[1][i] > '9')
            return FAILURE;
    }

    // Validate operand 2 (allow optional leading '-')
    int start2 = (argv[3][0] == '-') ? 1 : 0;
    if (argv[3][start2] == '\0') return FAILURE;

    for (int i = start2; argv[3][i]; i++)
    {
        if (argv[3][i] < '0' || argv[3][i] > '9')
            return FAILURE;
    }

    return SUCCESS;
}