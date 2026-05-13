#include "apc.h"

// Function to perform division using linked list 
void division(node *head_l1, node *head2, node *tail2, node **headR, node **tailR)
{
    node *l1_temp = head_l1;

    node *head1 = NULL, *tail1 = NULL;
    node *head_sr = NULL, *tail_sr = NULL;

    int sub_count;

    // Traverse each digit of dividend
    while(l1_temp != NULL)
    {
        insert_last(&head1, &tail1, l1_temp->data);
        
        if (head1 != NULL)
              remove_pre_zeros(&head1, &tail1);

        sub_count = 0;


        while(head1 != NULL && compare_list(head1, head2) != OPERAND2)
        {
            subtraction(tail1, tail2, &head_sr, &tail_sr);

            delete_list(&head1, &tail1);

            head1 = head_sr;
            tail1 = tail_sr;

            head_sr = tail_sr = NULL;

            sub_count++;
        }

        // store quotient digit
        insert_last(headR, tailR, sub_count);
       
        l1_temp = l1_temp->next; // Move to next digit of dividend
    }
   
    // remove leading zeros in result
    if(*headR != NULL)
        remove_pre_zeros(headR, tailR);

    
    // if result is empty → insert 0
    if (*headR == NULL)
    {
        insert_last(headR, tailR, 0);
    }
}