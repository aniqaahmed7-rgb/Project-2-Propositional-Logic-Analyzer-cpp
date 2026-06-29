#include<iostream>
#include<cmath>
#include<fstream>
using namespace std;

// Token function

int tokenize(const char input[], char tokens[][4])
{
	int count=0;
	int parenthesis=0;
	for(int i=0; input[i] != '\0'; i++)
	{
		if( input[i] == ' ')
		{
			continue;
		}
		else if(input[i] >= 'A' && input[i] <='Z' )
		{
			tokens[count][0]= input[i];
			tokens[count][1]='\0';
			count++;
		}
		else if( (input[i] == '!' && input[i+1] == '!' ) || (input[i] == '&' && input[i+1] == '&') || (input[i] == '|' && input[i+1] == '|') || (input[i] == '>' && input[i+1] == '>') || (input[i] == '=' && input[i+1] == '='))
		{
			cout<<"Invalid! NO double operators are allowed. "<< endl;
			return 0;
		}
		else if( input[i]=='!' || input[i]=='&' || input[i]=='|' || input[i]=='>' || input[i]=='=')
		{
			if(input[i+1] == '\0')
			{
				cout << "Invalid! Expression cannot end with an operator." << endl;
				return 0;
			}
			tokens[count][0]=input[i];
			tokens[count][1]='\0';
			count++;
		}
		else if( input[i] == '(')
		{
			tokens[count][0] = '(';
            tokens[count][1] = '\0';
            count++;
            parenthesis++; 
		}
		else if(input[i] == ')')
		{
			tokens[count][0] = ')';
            tokens[count][1] = '\0';
            count++;
            parenthesis--; 
            if( parenthesis < 0)
            {
            	cout<<"Invalid! missing parenthesis"<< endl;
            	return 0;
			}
		}
		else
		{
			cout<<"Invalid Token  Found: " << input[i] << endl;
			return 0;
		}
	}
	if( parenthesis != 0)
	{
		cout<<"Invalid"<< endl;
		return 0;
	}
	return count;
}



// separating the operand for later  (variables)
void add_vars_from_tokens(char tokens[][4], int token_count, char vars[], int &var_count)
{
    for (int i = 0; i < token_count; i++)
    {
        char ch = tokens[i][0];
        if (ch >= 'A' && ch <= 'Z')
        {
            bool found = false;
            for (int j = 0; j < var_count; j++)
            {
            	if (vars[j] == ch)
            	{
            		found = true; break; 
				}
			}
            if (!found)
            {
                vars[var_count] = ch;
                var_count++;
            }
        }
    }
}

int infix_to_postfix(char tokens[][4], int token_count, char output[][4])
{
	char stack[100][4];
	int top=-1;
	int out=0;
	for(int i=0; i<token_count; i++)
	{
		char ch=tokens[i][0];
		if(ch >= 'A' && ch <= 'Z')
		{
			output[out][0]=ch;
			output[out][1]='\0';
			out++;
		}
		else if (ch == '!' || ch == '&' || ch == '|' || ch == '>' || ch == '=')
		{
			while(top>=0)
			{
				char top_oper = stack[top][0];
				int top_prece = (top_oper == '!') ? 4 : ( top_oper == '&') ? 3 : ( top_oper == '|') ? 2 : (top_oper == '>' || top_oper == '=') ? 1 : 0;
				int curr_prece = (ch == '!') ? 4 : ( ch == '&') ? 3 : ( ch == '|') ? 2 : ( ch == '>' || ch == '=') ? 1 : 0;
				if ( top_prece > curr_prece)
				{
					output[out][0] = top_oper;
					output[out][1] = '\0';
					out++;
					top--;
				}
				else
				{
					break;
				}
			}
			top++;
			stack[top][0] = ch;
			stack[top][1]='\0';
		}
		else if ( ch == '(')
		{
			top++;
			stack[top][0] = '(';
			stack[top][1]='\0';
		}
		else if ( ch == ')')
		{
			while (stack[top][0] != '(')
            {
                output[out][0] = stack[top][0];
                output[out][1] = '\0';
                out++;
                top--;
            }
            top--;
		}
	}
	while ( top >= 0 )
	{
	
        output[out][0] = stack[top][0];
        output[out][1] = '\0';
        out++;
        top--;        
	}
	return out;
}


bool op_not(bool a)
{
    return !a;
}
bool op_and(bool a, bool b)
{
    return a && b;
}
bool op_or(bool a, bool b)
{
    return a||b;
}
bool op_implies(bool a, bool b)
{
	return !a||b;	
} 
bool op_equiv(bool a, bool b)
{
    return a==b;
}
bool evaluate_postfix(char postfix[][4], int n, bool values[26])
{
	bool stack[100];
	int top=-1;
	for(int i=0; i < n; i++)
	{
		char ch= postfix[i][0];
		if(ch >= 'A' && ch <= 'Z')
		{
			int index= ch-'A';
			stack[++top]= values[index];
		}
		else if (ch == '!')                 
		{
			bool a= stack[top--];
			stack[++top] = op_not(a);
		}
		else                                
		{
            bool b = stack[top--];
            bool a = stack[top--];
            bool result = false;
            if(ch=='&')
            {
            	result=op_and(a,b);
			}
			else if(ch=='|')
			{
				result=op_or(a,b);
			}
			else if(ch=='>')
			{
				result=op_implies(a,b);
			}
			else if(ch=='=')
			{
				result=op_equiv(a,b);
			}
            stack[++top] = result;
		}
	}
	return  stack[top];
}



void generate_truth_table(char vars[], int var_count, char premises_postfix[][50][4], int premise_len[], int num_of_premises, char conclusion_postfix[][4], int concl_len)
{
	int rows= (int)pow(2,var_count);
	for(int i=0; i<var_count; i++)
	{
		cout<<vars[i]<<" ";
	}
	for(int i=0; i<num_of_premises ; i++)
    {
    	cout << "P" << i+1;
	}
	cout<<"C" << endl;
	for(int j=0; j<rows; j++)
	{
		bool values[26]= {0};
		for(int k=0; k < var_count; k++ )
		{
			int  val = (int)pow(2, var_count - k - 1);
			values[vars[k] - 'A']= (j / val) % 2;
            cout << values[vars[k] - 'A'] << " ";
		}
		for(int p=0; p<num_of_premises; p++)
        {
            bool res = evaluate_postfix(premises_postfix[p], premise_len[p], values);
            cout << res << " ";
        }
        bool cres = evaluate_postfix(conclusion_postfix, concl_len, values);
        cout << cres;
        cout<<endl;
	}
	
}


bool validate_argument(char premises_postfix[][50][4], int premise_len[], int num_of_premises, char conclusion_postfix[][4], int concl_len, char vars[], int var_count)
{
    int rows = (int)pow(2, var_count);
    for (int i = 0; i < rows; i++)
    {
        bool values[26] = {0};
        for (int j = 0; j < var_count; j++)
        {
            int val = (int)pow(2, var_count - j - 1);
            values[vars[j] - 'A'] = (i / val) % 2;
        }
        bool all_true = true;
        for (int k = 0; k< num_of_premises; k++)
        {
            bool prem_result = evaluate_postfix(premises_postfix[k], premise_len[k], values);
            if (!prem_result)
            {
                all_true = false;
                break;
            }
        }
        bool concl_result = evaluate_postfix(conclusion_postfix, concl_len, values);
        if (all_true && !concl_result)
        {
            cout << "Argument INVALID at row " << i + 1 << endl;
            // print counterexample
            for (int v=0; v<var_count; v++) cout << vars[v] << "=" << values[vars[v]-'A'] << " ";
            cout << endl;
            return false;
        }
    }
    cout << "\nArgument is VALID.\n";
    return true;
}



bool check_equivalence(char expr1[], char expr2[], char vars[], int var_count)
{
	char tokens1[50][4], tokens2[50][4];
	int token_count1= tokenize(expr1,tokens1);
	int token_count2= tokenize(expr2,tokens2);
	if(token_count1 == 0 || token_count2 == 0 )
	{
		cout<<"Invalid Tokens in expression!" << endl;
		return false;
	}
	var_count= 0;
	add_vars_from_tokens(tokens1, token_count1, vars, var_count);
	add_vars_from_tokens(tokens2, token_count2, vars, var_count);
	cout<<"Variables used are: " << endl;
	for(int i=0; i<var_count; i++)
	{
		cout<< vars[i] << " ";
	}
	cout<<endl;
	char postfix1[50][4], postfix2[50][4];
	int postfix_len1= infix_to_postfix(tokens1, token_count1, postfix1);
	int postfix_len2= infix_to_postfix(tokens2, token_count2, postfix2);
	int rows= pow(2,var_count);
	bool values[26];
	bool equivalent = true;
	for(int i = 0; i < rows; i++)
	{
	    for(int j = 0; j < var_count; j++)
	    {
	        int val = pow(2, var_count - j - 1);
	        values[vars[j] - 'A'] = (i / val) % 2;
		}
	    bool res1 = evaluate_postfix(postfix1, postfix_len1, values);
	    bool res2 = evaluate_postfix(postfix2, postfix_len2, values);
	    if(res1 != res2)
	    {
	        equivalent = false;
	
	        cout << "Difference found at row " << i + 1 << endl;
	        cout << "Expression 1: " << res1 << "  Expression 2: " << res2 << endl;
	    }
	}	
	if(equivalent)
	{
	    cout << "\nThe two expressions are logically equivalent." << endl;
	}
	else
	{
	    cout << "\nThe two expressions are NOT logically equivalent." << endl;
	}
	return equivalent;
	} 	
void save_as_txt(const char filename[], char vars[], int num_of_premises, char premises[][100], char conclusion[100],  int var_count, char premises_postfix[][50][4], int premise_len[],char conclusion_postfix[][4], int concl_len)
{
	ofstream file(filename);
	file<<"Logic results saved: "<<"\n";
	file<<"Variables: "<<"\n";
	for(int i=0; i<var_count; i++)
	{
		file<<vars[i]<< " ";
	}
	file<<"\n";
	file<<"Premises: "<<"\n";
	for(int i=0; i < num_of_premises; i++)
	{
		file<<premises[i];
	}
	file<<endl;
	file<<"Conclusion: "<< "\n";
	file<<conclusion<<"\n";
	file<<"END"<< "\n";
	file.close();
}

int main()
{
	char premises[5][100];
	char conclusion[100];
	int num_of_premises;
	char tokens[50][4];
	int token_count;
	char premises_postfix[5][50][4];
    int premise_len[5];
	char conclusion_postfix[50][4];
	int concl_len;
	char expr1[100];
	char expr2[100];
	

	cout<<"Enter the number of premises: ";
	cin>>num_of_premises;
	cin.ignore();
	for(int i=0; i<num_of_premises; i++)
	{
		cout<<"Enter the premises: "<< i+1 <<" ";
	    cin.getline (premises[i], 100);
	}

	cout<<"Enter the conclusion: ";
	cin.getline(conclusion, 100);

	// tokenize each premise, collect vars, convert to postfix
	char vars[26];
	int var_count = 0;
	for(int i=0; i<num_of_premises; i++)
	{
		cout<<"Checking Premises: "<<i+1 <<" ";
		token_count= tokenize(premises[i], tokens);
		if(token_count == 0)
		{
			cout<<"Invalid tokens"<<endl;
			return 0;
		}
		else
		{
			cout<<"Total tokens for Premises: "<< token_count << endl;
         	for(int t=0; t < token_count; t++)
         	{
		       cout<<tokens[t]<< endl;
	        }
	        add_vars_from_tokens(tokens, token_count, vars, var_count); 
	        premise_len[i] = infix_to_postfix(tokens, token_count, premises_postfix[i]); 
		}
	}

	// conclusion tokenize, collect vars, convert to postfix
	cout<<"Checking Conclusion: "<<" ";
	token_count= tokenize(conclusion, tokens);
	if(token_count == 0)
	{
		cout<<"Invalid tokens"<<endl;
		return 0;
	}
	else
	{
		cout<<"Total tokens for Conclusion: "<< token_count << endl;
     	for(int t=0; t < token_count; t++)
     	{
	       cout<<tokens[t]<< endl;
        }
        add_vars_from_tokens(tokens, token_count, vars, var_count); 
        concl_len = infix_to_postfix(tokens, token_count, conclusion_postfix); 
    }

	cout<<"Variables are: " << var_count<< endl;

    // print conclusion postfix (for checking)
    cout << "Postfix Expression (conclusion): ";
    for(int i=0; i < concl_len; i++)
    {
        cout << conclusion_postfix[i] << " ";
    }
    cout << endl << endl;

    // ask user values for each found variable
    cout << "\nVARIABLE ASSIGNMENTS: \n";
	bool values[26] = {0};
	for(int v = 0; v < var_count; v++)
	{
	    char ch = vars[v];
	    int x;
	
	    cout << ch << " (0 = False, 1 = True): ";
	    cin >> x;
	
	    values[ch - 'A'] = (x != 0);
	}
	bool result = evaluate_postfix(conclusion_postfix, concl_len, values);
	cout << "\nEvaluation Result: ";
	if(result)
	{
		cout << "TRUE" << endl;	
	}
	else
	{
		cout << "FALSE" << endl;
	}
   int choices;
do
{
	cout<<"------------------LOGIC MENU--------------------"<<endl;
	cout<<"1. Generate truth table for expression"<<endl;
	cout<<"2. Validate an argument (premises ? conclusion)" <<endl;
	cout<<"3. Check equivalence of two expressions"<<endl;
	cout << "4. Save results to a text file" << endl;
	cout<<"5. Exit" << endl;
    cin>> choices;
	switch(choices)
	{
		case 1:
			{
				 generate_truth_table(vars, var_count,premises_postfix, premise_len, num_of_premises,conclusion_postfix, concl_len);
				 break;
			}
		case 2:
		    {
		    	validate_argument(premises_postfix, premise_len, num_of_premises, conclusion_postfix, concl_len, vars, var_count);
		    	break;
			}	
		case 3:
		    {
		    	cin.ignore();
                cout<<"Enter the first expression : ";
                cin.getline(expr1,100);
                cout<<"Enter the second expression : ";
                cin.getline(expr2,100);
                check_equivalence(expr1, expr2, vars, var_count);
                break;
			}
		case 4:
		    {
		    	char filename[100];
		    	cout << "Enter the filename (e.g. results.txt): ";
    			cin >> filename;
				save_as_txt(filename, vars, num_of_premises, premises, conclusion, var_count, premises_postfix, premise_len, conclusion_postfix, concl_len);
				cout << "Results saved successfully!\n";
    			break;
			}		
	}
}
while ( choices != 5);
   return 0;
}
