#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "expenses.dat"
#define MAX 100


// Expense categories
enum Category
{
    FOOD,
    ENTERTAINMENT,
    SHOPPING,
    EDUCATION,
    OTHER
};


// Structure
struct Expense
{
    int id;
    enum Category category;
    float amount;
    char date[15];
};


struct Expense expenses[MAX];
int count = 0;


// Convert category number to name
char* getCategory(enum Category c)
{
    switch(c)
    {
        case FOOD:
            return "Food";

        case ENTERTAINMENT:
            return "Entertainment";

        case SHOPPING:
            return "Shopping";

        case EDUCATION:
            return "Education";

        default:
            return "Other";
    }
}


// Load data from file
void loadData()
{
    FILE *fp;

    fp = fopen(FILE_NAME,"rb");

    if(fp == NULL)
        return;


    fread(&count,sizeof(int),1,fp);

    fread(expenses,
          sizeof(struct Expense),
          count,
          fp);


    fclose(fp);
}


// Save data to file
void saveData()
{
    FILE *fp;

    fp = fopen(FILE_NAME,"wb");


    if(fp == NULL)
    {
        printf("File error!");
        return;
    }


    fwrite(&count,sizeof(int),1,fp);

    fwrite(expenses,
           sizeof(struct Expense),
           count,
           fp);


    fclose(fp);
}



// Add expense
void addExpense()
{
    printf("\nEnter ID: ");
    scanf("%d",&expenses[count].id);


    printf("\nCategory");
    printf("\n0.Food");
    printf("\n1.Entertainment");
    printf("\n2.Shopping");
    printf("\n3.Education");
    printf("\n4.Other");


    printf("\nChoose category: ");
    scanf("%d",&expenses[count].category);


    printf("Enter Amount: ");
    scanf("%f",&expenses[count].amount);


    printf("Enter Date: ");
    scanf("%s",expenses[count].date);


    count++;


    saveData();


    printf("\nExpense added successfully");
}



// Display expenses
void viewExpenses()
{
    int i;


    if(count==0)
    {
        printf("\nNo expenses found");
        return;
    }


    for(i=0;i<count;i++)
    {
        printf("\n----------------");
        printf("\nID: %d",
        expenses[i].id);

        printf("\nCategory: %s",
        getCategory(expenses[i].category));

        printf("\nAmount: %.2f",
        expenses[i].amount);

        printf("\nDate: %s",
        expenses[i].date);
    }
}


// Calculate total
void totalExpense()
{
    float total=0;
    int i;


    for(i=0;i<count;i++)
    {
        total += expenses[i].amount;
    }


    printf("\nTotal Expense = %.2f",total);
}


// Search category
void searchExpense()
{
    int category;
    int i;
    int found=0;


    printf("\nEnter category number: ");
    scanf("%d",&category);


    for(i=0;i<count;i++)
    {
        if(expenses[i].category == category)
        {
            printf("\nAmount: %.2f",
            expenses[i].amount);

            printf("\nDate: %s",
            expenses[i].date);

            found=1;
        }
    }


    if(found==0)
        printf("\nNo record found");
}


// Sort by amount
void sortExpense()
{
    int i,j;
    struct Expense temp;


    for(i=0;i<count-1;i++)
    {
        for(j=0;j<count-i-1;j++)
        {
            if(expenses[j].amount <
               expenses[j+1].amount)
            {
                temp=expenses[j];
                expenses[j]=expenses[j+1];
                expenses[j+1]=temp;
            }
        }
    }


    printf("\nSorted successfully");

    saveData();
}



int main()
{
    int choice;


    loadData();


    do
    {
        printf("\n\n===== EXPENSE TRACKER =====");

        printf("\n1. Add Expense");
        printf("\n2. View Expenses");
        printf("\n3. Total Expense");
        printf("\n4. Search Category");
        printf("\n5. Sort Expense");
        printf("\n6. Exit");


        printf("\nEnter choice: ");
        scanf("%d",&choice);



        switch(choice)
        {
            case 1:
                addExpense();
                break;

            case 2:
                viewExpenses();
                break;

            case 3:
                totalExpense();
                break;

            case 4:
                searchExpense();
                break;

            case 5:
                sortExpense();
                break;

            case 6:
                saveData();
                printf("\nData saved. Exiting...");
                break;

            default:
                printf("\nInvalid choice");
        }


    }while(choice!=6);


    return 0;
}