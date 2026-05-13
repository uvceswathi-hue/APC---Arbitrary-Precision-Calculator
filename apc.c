#include "apc.h"

// Function definitions

// Function to validate command line arguments
int cla_validation(int argc, char *argv[])
{
    if(argc != 4)
    {
        printf("Usage:%s <opr1> <operator> <opr2>\n", argv[0]);
        return 0;
    }

     // 2. Validate operand1
    for (int i = 0; argv[1][i] != '\0'; i++)
    {
        if (i == 0 && (argv[1][i] == '+' || argv[1][i] == '-'))
            continue;

        if(!isdigit(argv[1][i]))
        {
            printf("Operand1 should contain only digits\n");
            return 0;
        }
    }

    // 3. Validate operand2
    for (int i = 0; argv[3][i] != '\0'; i++)
    {
        if (i == 0 && (argv[3][i] == '+' || argv[3][i] == '-'))
           continue;

        if(!isdigit(argv[3][i]))
        {
            printf("Operand2 should contain only digits\n");
            return 0;
        }
    }

    return 1;
}

int insert_first(node **head, node **tail, int data)
{
		node *newnode = malloc(sizeof(node));
    
        if(newnode == NULL)
        {
			return FAILURE; 
        }
    
        newnode->data = data;
        newnode->prev = NULL;
        newnode->next = NULL;
    
        if(*head == NULL)
        {
        *head = newnode;
        *tail = newnode;
       
        }
        else
        {
            newnode->next = *head;

           (*head)->prev = newnode;
         *head = newnode;
        }
    
        return SUCCESS;

}

 int insert_last(node **head, node **tail, int data)
   {
    
    node *new = malloc(sizeof(node));
        
        if(!new)
        {
            return FAILURE;
        }
        
        new->data = data;
        new->prev = NULL;
        new->next = NULL;
        
        if(*head == NULL)
        {
            *head = *tail = new;
            
            return SUCCESS;
        }
        else
        {
            (*tail)->next = new;
        new->prev = *tail;
        (*tail) = new;

        }
        
        return SUCCESS;

    }
    
 int delete_list(node **head, node **tail)
{
    if(*head == NULL)
    {
        return FAILURE;
    }
    
    node *temp;
    
    while(*head != NULL)
    {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
    
    *tail = NULL;
    
    return SUCCESS;

}   

void print_list(node *head)
{
	/* Cheking the list is empty or not */
	if (head == NULL)
	{
        return;
		// printf("INFO : List is empty\n");
	}
	else
	{
	    printf("Head -> ");
	    while (head)		
	    {
		    /* Printing the list */
		    printf("%d ", head -> data);

		    /* Travering in forward direction */
		    head = head -> next;
		    if (head)
		        printf(" ");
	    }
    	printf(" Tail\n");
    }
}


    
int list_len(node *head)
{
    int count = 0;

    while(head != NULL)
    {
        count++;
        head = head->next;
    }
        return count;
}

int compare_list(node *head1, node *head2)
{
    node * temp1 = head1;
    node *temp2 = head2;

    int list1_len = list_len(head1); 
    int list2_len = list_len(head2);
    
    if(list1_len > list2_len)
    {
        return OPERAND1;
    }
    else if(list1_len < list2_len)
    {
        return OPERAND2;
    }

    while(temp1 != NULL && temp2 != NULL)
    {
        if(temp1->data > temp2->data)
        {
            return OPERAND1;
        }
        else if(temp1->data < temp2->data)
        {
            return OPERAND2;
        }

        temp1 = temp1->next;
        temp2 = temp2->next;

    }

    return SAME;
}  

void remove_pre_zeros(node **head, node **tail)
{

    while(*head != NULL &&  (*head)->data == 0 && (*head)->next != NULL)
    {
        node *temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }
}

void create_list(char *oper, node **head, node **tail)
{
    int i = 0;

    while(oper[i] != '\0')
    {
        int digit = oper[i] - '0';

        if(!insert_last(head, tail, digit))
        {
            printf("Memory allocation failed\n");
            exit(1);
        }
        i++;
    }
}