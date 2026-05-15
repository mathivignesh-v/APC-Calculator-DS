#include "apc.h"

// Compare function
int compare_lists(node *head1, node *head2)
{
    int len1 = 0, len2 = 0;
    node *t1 = head1, *t2 = head2;

    while (t1) { len1++; t1 = t1->next; }
    while (t2) { len2++; t2 = t2->next; }

    if (len1 > len2) return 1;
    if (len1 < len2) return -1;

    while (head1 && head2)
    {
        if (head1->data > head2->data) return 1;
        if (head1->data < head2->data) return -1;

        head1 = head1->next;
        head2 = head2->next;
    }
    return 0;
}

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    int diff, borrow = 0;

    while (tail1 != NULL)
    {
        diff = tail1->data - borrow;

        if (tail2 != NULL)
        {
            diff -= tail2->data;
            tail2 = tail2->prev;
        }

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_first(headR, tailR, diff);
        tail1 = tail1->prev;
    }

    remove_pre_zeros(headR);
}