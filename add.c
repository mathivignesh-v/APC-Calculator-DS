#include "apc.h"

void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;
    node *temp2 = tail2;

    int sum = 0, carry = 0;

    while (temp1 != NULL || temp2 != NULL || carry != 0)
    {
        sum = carry;

        // Add digit from first number
        if (temp1 != NULL)
        {
            sum += temp1->data;
            temp1 = temp1->prev;
        }

        // Add digit from second number
        if (temp2 != NULL)
        {
            sum += temp2->data;
            temp2 = temp2->prev;
        }

        // Calculate carry
        carry = sum / 10;

        // Insert result digit at front
        insert_first(headR, tailR, sum % 10);
    }
}