#include "apc.h"

int main(int argc, char *argv[])
{
    int cmp = 0;
    node *head1 = NULL, *tail1 = NULL;
    node *head2 = NULL, *tail2 = NULL;
    node *headR = NULL, *tailR = NULL;

    char op;
    char *opr1 = NULL;
    char *opr2 = NULL;
    int sign1 = 1, sign2 = 1, signR = 1;

    
    if (argc == 2)
    {
        int len = strlen(argv[1]);
        opr1 = malloc(len + 1);
        opr2 = malloc(len + 1);

        if (!opr1 || !opr2) {
            printf("Memory allocation failed\n");
            return 0;
        }

        int i = 0, j = 0, k = 0;

        
        if (argv[1][i] == '-') opr1[j++] = argv[1][i++];
        while (argv[1][i] >= '0' && argv[1][i] <= '9') opr1[j++] = argv[1][i++];
        opr1[j] = '\0';

        op = argv[1][i++]; // operator

        
        if (argv[1][i] == '-') opr2[k++] = argv[1][i++];
        while (argv[1][i] >= '0' && argv[1][i] <= '9') opr2[k++] = argv[1][i++];
        opr2[k] = '\0';
    }
    else if (argc == 4)
    {
        if (cla_validation(argc, argv) == FAILURE)
        {
            printf("ERROR: Invalid arguments\n");
            return 0;
        }
        opr1 = argv[1];
        opr2 = argv[3];
        op = argv[2][0];
    }
    else
    {
        printf("Usage:\n./apc 2 + 2\n./apc 2+2\n");
        return 0;
    }

    
    if (opr1[0] == '-') sign1 = -1;
    if (opr2[0] == '-') sign2 = -1;

    
    create_list(opr1, &head1, &tail1);
    create_list(opr2, &head2, &tail2);

    remove_pre_zeros(&head1);
    remove_pre_zeros(&head2);

    cmp = compare_lists(head1, head2);

    // Algebraic logic
    switch(op)
    {
        case '+':
            if (sign1 == sign2) 
            {
                addition(tail1, tail2, &headR, &tailR);
                signR = sign1;
            } else 
            {
                if (sign1 == 1) 
                { 
                    if (cmp == 0) 
                    { 
                        insert_first(&headR, &tailR, 0); signR = 1; 
                    }
                    else if (cmp > 0) 
                    {
                         subtraction(tail1, tail2, &headR, &tailR); signR = 1; 
                    }
                    else 
                    { 
                        subtraction(tail2, tail1, &headR, &tailR); signR = -1; 
                    }
                } 
                else
                 { 
                    if (cmp == 0) 
                    { 
                        insert_first(&headR, &tailR, 0); signR = 1; 
                    }
                    else if (cmp > 0) 
                    { 
                        subtraction(tail1, tail2, &headR, &tailR); signR = -1; 
                    }
                    else 
                    { 
                        subtraction(tail2, tail1, &headR, &tailR); signR = 1; 
                    }
                }
            }
            break;

        case '-':
            if (sign1 != sign2) 
            { 
                addition(tail1, tail2, &headR, &tailR);
                signR = sign1;
            } 
            else 
            {
                if (sign1 == 1) 
                { 
                    if (cmp == 0) 
                    { 
                        insert_first(&headR, &tailR, 0); signR = 1; 
                    }
                    else if (cmp > 0) 
                    { 
                        subtraction(tail1, tail2, &headR, &tailR); signR = 1; 
                    }
                    else 
                    { 
                        subtraction(tail2, tail1, &headR, &tailR); signR = -1; 
                    }
                } 
                else 
                { 
                    if (cmp == 0) 
                    { 
                        insert_first(&headR, &tailR, 0); signR = 1;
                     }
                    else if (cmp > 0) 
                    { 
                        subtraction(tail1, tail2, &headR, &tailR); signR = -1; 
                    }
                    else { subtraction(tail2, tail1, &headR, &tailR); signR = 1; }
                }
            }
            break;

        case 'x':
        case 'X':
            multiplication(tail1, tail2, &headR, &tailR);
            signR = (sign1 == sign2) ? 1 : -1;
            break;

        case '/':
            
            if (head2 == NULL || (head2->data == 0 && head2->next == NULL)) {
                printf("Error: Division by zero\n");
                goto cleanup; 
            }

            
            if (head1 == NULL || (head1->data == 0 && head1->next == NULL)) {
                printf("Error: Cannot divide 0 by any number\n");
                goto cleanup;
            }

            division(head1, head2, &headR, &tailR);
            signR = (sign1 == sign2) ? 1 : -1;
            break;

        default:
            printf("Invalid operator\n");
            goto cleanup;
    }

    if (headR && headR->data == 0 && headR->next == NULL) {
        signR = 1;
    }

    
    printf("Result: ");
    if (signR == -1)
        printf("-");

    print_list(headR);
    printf("\n");

cleanup:
    if (argc == 2) {
        free(opr1);
        free(opr2);
    }
    return 0;
}