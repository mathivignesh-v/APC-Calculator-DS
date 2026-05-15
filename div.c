#include "apc.h"

void division(node *head1, node *head2, node **headR, node **tailR)
{
    
    if (head2 == NULL || (head2->data == 0 && head2->next == NULL))
    {
        printf("Error: Division by zero\n");
        return;
    }


    if (compare_lists(head1, head2) < 0)
    {
        insert_last(headR, tailR, 0);
        return;
    }

    
    node *tail2 = head2;
    while (tail2->next)
        tail2 = tail2->next;

    node *tempHead = NULL, *tempTail = NULL;
    node *t1 = head1;

    int started = 0; 

    
    while (t1 != NULL)
    {
        
        if (tempHead == NULL)
        {
            insert_last(&tempHead, &tempTail, t1->data);
        }
        else
        {
            insert_last(&tempHead, &tempTail, t1->data);
        }

        
        remove_pre_zeros(&tempHead);

        int count = 0;

    
        while (compare_lists(tempHead, head2) >= 0)
        {
            node *resH = NULL, *resT = NULL;

            subtraction(tempTail, tail2, &resH, &resT);

            delete_list(&tempHead, &tempTail);

            tempHead = resH;
            tempTail = resT;

            remove_pre_zeros(&tempHead);

            
            if (tempHead == NULL)
            {
                insert_last(&tempHead, &tempTail, 0);
            }

            count++;
        }

        
        if (count != 0 || started)
        {
            insert_last(headR, tailR, count);
            started = 1;
        }

        t1 = t1->next;
    }

    
    if (*headR == NULL)
    {
        insert_last(headR, tailR, 0);
    }

    
    delete_list(&tempHead, &tempTail);
}