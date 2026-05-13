#include "apc.h"
    
void addition(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp1 = tail1;  // Pointer to traverse first number from last digit
    node *temp2 = tail2;  // Pointer to traverse second number from last digit
    int carry = 0;

    // Loop until both lists are traversed and no carry left
    while(temp1 != NULL || temp2 != NULL || carry != 0)
    {
        int sum = carry;

        // If digit exists in first number
        if(temp1 != NULL)
        {
            sum = sum + temp1->data;
            temp1 = temp1->prev;
        }
        
        // If digit exists in second number
        if(temp2 != NULL)
        {
            sum = sum + temp2->data;
            temp2 = temp2->prev;
        }


        carry = sum / 10;
        int digit = sum % 10;
        
        // Insert result digit at beginning
        insert_first(headR, tailR, digit);        

    }
    
}
