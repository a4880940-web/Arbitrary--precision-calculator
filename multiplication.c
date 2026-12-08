#include "apc.h"

int multiplication(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR,int sign1, int sign2)
{
    Dlist *temp1, *temp2;
    Dlist *headT = NULL, *tailT = NULL;

    int carry, product, zero_count = 0;
    int result_sign = sign1 * sign2;

    temp2 = *tail2;

    while (temp2 != NULL)
    {
        temp1 = *tail1;
        carry = 0;

        /* Temporary list for each multiplication row */
        headT = NULL;
        tailT = NULL;

        for (int i = 0; i < zero_count; i++)
            insert_first(&headT, &tailT, 0);

        while (temp1 != NULL)
        {
            product = (temp1->data * temp2->data) + carry;

            carry = product / 10;
            product = product % 10;

            insert_first(&headT, &tailT, product);

            temp1 = temp1->prev;
        }

        if (carry)
            insert_first(&headT, &tailT, carry);

        /* Add temporary result to final result */
        Dlist *t1 = tailT;
        Dlist *t2 = *tailR;

        int sum, c = 0;

        while (t1 != NULL || t2 != NULL || c)
        {
            sum = c;

            if (t1 != NULL)
            {
                sum += t1->data;
                t1 = t1->prev;
            }

            if (t2 != NULL)
            {
                sum += t2->data;
                t2 = t2->prev;
            }

            c = sum / 10;
            sum = sum % 10;

            insert_first(headR, tailR, sum);
        }

        /* Free temporary list */
        while (headT != NULL)
        {
            Dlist *del = headT;
            headT = headT->next;
            free(del);
        }

        tailT = NULL;

        zero_count++;
        temp2 = temp2->prev;
    }

    /* Remove leading zeros */
    while (*headR != NULL &&
           (*headR)->data == 0 &&
           (*headR)->next != NULL)
    {
        Dlist *del = *headR;
        *headR = (*headR)->next;
        (*headR)->prev = NULL;
        free(del);
    }

    /* Print negative sign only for nonzero result */
    if (result_sign == -1 &&
        !((*headR)->data == 0 && (*headR)->next == NULL))
    {
        printf("-");
    }

    return SUCCESS;
}