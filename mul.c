#include "apc.h"


// Function to multiply two numbers using linked list
void multiplication(node *tail1, node *tail2, node **headR, node **tailR)
{
    node *temp2 = tail2;

    node *headR1 = NULL, *tailR1 = NULL;  // final result list

    int count = 0;

    // Traverse each digit of second number
    while(temp2 != NULL)
    {
        node *temp1 = tail1;

        node *headR2 = NULL, *tailR2 = NULL;   // partial result list
        
        int carry = 0;

        for(int i=0;i<count;i++)
        {
            insert_first(&headR2, &tailR2, 0);
        }
        
        // Multiply each digit of first number with current digit of second
        while(temp1 != NULL)
        {
            int product = (temp1->data * temp2->data) + carry;

            int digit = product % 10;
            carry = product / 10;

            insert_first(&headR2, &tailR2, digit);  // Store digit in partial result

            temp1 = temp1->prev;
        }

         // insert remaining carry
        if(carry > 0)
        {
            insert_first(&headR2, &tailR2, carry);
        }

         // add partial result to final result
        if(headR1 == NULL)
        {
            headR1 = headR2;
            tailR1 = tailR2;
        }
        else
        {
            node *head_AR = NULL, *tail_AR = NULL;

            addition(tailR1, tailR2, &head_AR, &tail_AR); // Add previous result + new partial

            delete_list(&headR1, &tailR1); // Free old result
            delete_list(&headR2, &tailR2); // Free partial result

            headR1 = head_AR;  // Update final result
            tailR1 = tail_AR;

            head_AR = tail_AR = NULL;
        }

        temp2 = temp2->prev;
        count++;
    }

    // assign final result
    *headR = headR1;
    *tailR = tailR1;
    

}