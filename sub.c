#include "apc.h"

void subtraction(node *tail1, node *tail2, node **headR, node **tailR)
{
    //Declare two variables
    node *temp1 = tail1;
    node *temp2 = tail2;
    int borrow = 0;

    // Traverse until first number digits are completed
    while(temp1 != NULL)
    {
        int digit1 = temp1->data-borrow;

        int digit2 = (temp2 != NULL) ? temp2->data : 0;
        
        // If borrowing is required
        if(digit1 < digit2)
        {
            digit1 = digit1 + 10;
            borrow = 1;
        }
        else
        {
            borrow = 0;
        }

        insert_first(headR, tailR, digit1 - digit2);

        temp1 = temp1->prev;      // Move to previous digit of first number

        if(temp2 != NULL)
        {
            temp2 = temp2->prev;  // Move to previous digit of second number
        }
    }

    // Remove leading zeros from result
    remove_pre_zeros(headR, tailR);

}
