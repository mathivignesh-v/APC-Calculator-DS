#include "apc.h"

void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *t2 = tail2;
    int zeros = 0;

    while (t2)
    {
        node *t1 = tail1;
        node *tempH = NULL, *tempT = NULL;

        int carry = 0;

        while (t1)
        {
            int prod = t1->data * t2->data + carry;
            carry = prod / 10;

            insert_first(&tempH, &tempT, prod % 10);

            t1 = t1->prev;
        }

        if (carry)
            insert_first(&tempH, &tempT, carry);

        // add zeros
        for (int i = 0; i < zeros; i++)
            insert_last(&tempH, &tempT, 0);

        // add to result
        node *newH = NULL, *newT = NULL;
        addition(tempT, *tailR, &newH, &newT);

        delete_list(headR, tailR);
        *headR = newH;
        *tailR = newT;

        delete_list(&tempH, &tempT);

        zeros++;
        t2 = t2->prev;
    }
}