/*
Name: Swathi H S
Class: 25036B
Start Date: 24-3-2026
End Date: 8-4-2026
Project Name: APC Project
Description: The Arbitrary Precision Calculator (APC) is a program used to perform arithmetic operations on 
very large numbers that cannot be handled by standard data types. 
It typically uses data structures like linked lists to store and process each digit 
individually for accurate computation. */


#include "apc.h"

int main(int argc, char *argv[])
{
    node *head1 = NULL, *tail1 = NULL, *head2 = NULL, *tail2 = NULL, *headR = NULL, *tailR = NULL;
    
	int sign1 = 1, sign2 = 1, result_sign = 1;

    // ------------------- VALIDATION -------------------
	if(!cla_validation(argc, argv))
	{
		return 1;
	}

	// ------------------- SIGN EXTRACTION -------------------
	if(argv[1][0] == '-')
	   sign1 = -1;

	if(argv[3][0] == '-')
	   sign2 = -1;

	// ------------------- SKIP SIGN -------------------
	char *op1 = (argv[1][0] == '+' || argv[1][0] == '-') ? argv[1] + 1 : argv[1];
	char *op2 = (argv[3][0] == '+' || argv[3][0] == '-') ? argv[3] + 1 : argv[3];
	

    // Create 2 lists of operands
	create_list(op1, &head1, &tail1);
    create_list(op2, &head2, &tail2);

	printf("Lists created successfully\n");
	
  
	char oper = argv[2][0];

    switch(oper)
    {
	    case '+':
		{
			if(sign1 == sign2)
			{
				addition(tail1, tail2, &headR, &tailR);
				result_sign = sign1;
			}
			else
			{
				int ret = compare_list(head1, head2);

				if(ret == OPERAND1)
				{
					subtraction(tail1, tail2, &headR, &tailR);
					result_sign = sign1;
				}
				else if(ret == OPERAND2)
				{
					subtraction(tail2, tail1, &headR, &tailR);
					result_sign = sign2;
				}
				else
				{
					printf("0\n");
					return 0;
				}
			}
			break;
		}

	    case '-':
		{
			if(sign1 != sign2)
			{
				addition(tail1, tail2, &headR, &tailR);
				result_sign = sign1;
			}
			else
			{
				int ret = compare_list(head1, head2);

			    if(ret == OPERAND1)
			    {
					subtraction(tail1, tail2, &headR, &tailR);
					result_sign = sign1;
				}
				else if(ret == OPERAND2)
			    {
					subtraction(tail2, tail1, &headR, &tailR);
					result_sign = (sign1 == 1) ? -1 : 1;
				}
				else
			    {
					printf("0\n");
					return 0;
				}
			}
			break;
		}
	
	    case 'x':
	    case 'X':
		case '*':
		{
			multiplication(tail1, tail2, &headR, &tailR);
			result_sign = sign1 * sign2;
			break;
		}

	    case '/':
		{
			// Check division by zero
			if(head2 == NULL || (head2->data == 0 && head2->next == NULL))
		    {
				printf("Error: Division by zero\n");
			    break;
		    }

		    // Compare operands
			int ret = compare_list(head1, head2);

		    if(ret == OPERAND2)
		    {
				// operand1 < operand2 → result is 0
			    insert_first(&headR, &tailR, 0);
				result_sign = 1;
		    }
		    else
		    {
				division(head1, head2, tail2, &headR, &tailR);
				result_sign = sign1 * sign2;
		    }
		
			remove_pre_zeros(&headR, &tailR);
			break;
		}
		
		// -------- INVALID OPERATOR --------
		default:
	        printf("Invalid operator\n");
			return 0;
    }

	// ------------------- PRINT RESULT -------------------
	if(result_sign == -1)
	   printf("-");

	print_list(headR);

	return 0;
}	
		