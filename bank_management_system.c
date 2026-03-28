#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Bank_Account{
    int acc_no;
    char name[50];
    float balance;


};


void create();
void Deposite();
void Withdraw();
void Check();
void view();


void create(){
    struct Bank_Account a;

    FILE *ptr;
    ptr = fopen("Bank_Data.txt","a");

  if(ptr == NULL){
        printf("\nFile not found!");
        return;
    }

    printf("\nEnter account n.o:");
    scanf("%d",&a.acc_no);

    printf("\nEnter Name:");
    scanf("%s",a.name);
    
    printf("\nEnter Balance:");
    scanf("%f",&a.balance);


    fprintf(ptr,"%d %49s %f\n",a.acc_no,a.name,a.balance);

    printf("\nAccount created successfully !!");

    fclose(ptr);

}

void Deposite(){

    int acc;

    float amt;
    int found = 0;

    struct Bank_Account a;

    FILE *ptr;
    FILE *temp;

    temp = fopen("temporary_data.txt","w");

    ptr = fopen("Bank_Data.txt","r");

    printf("\nEnter the account n.o:");

    scanf("%d",&acc);

    
    printf("\nEnter the amount to deposite");

    scanf("%f",&amt);

    if(ptr == NULL){
        printf("\nFile not found!");
        return;
    }

    while(fscanf(ptr,"%d %49s %f",&a.acc_no,a.name,&a.balance)!=EOF){

        if(a.acc_no == acc){

        


          a.balance += amt;
     
     
          found = 1;
     
     
     
        }

    
        fprintf(temp,"%d %49s %f\n",a.acc_no,a.name,a.balance);
    }






if(!found){
    
    printf("\nAccount not found!!");
}
else{
    printf("\nAmount Deposited Successfully!!");
    
}

fclose(ptr);
fclose(temp);

remove("Bank_Data.txt");
rename("temporary_data.txt","Bank_Data.txt");


    




}



void Withdraw(){
    int acc;
    float amt;
    int found = 0;

    struct Bank_Account a;

    FILE *ptr;
    FILE *temp;

    temp = fopen("temporary_data.txt","w");

    ptr = fopen("Bank_Data.txt","r");

    if(ptr == NULL){
        printf("\nFile not found!");
        return;
    }

    printf("\nEnter account n.o:");
    scanf("%d",&acc);

    printf("\nEnter amount to withdraw:");
    scanf("%f",&amt);

    while(fscanf(ptr,"%d %49s %f",&a.acc_no,a.name,&a.balance)!=EOF){

        
        if(a.acc_no == acc){
            
          

           
            if(amt > a.balance){

                printf("\nInsufficient Balance !!");

            }
            else{
                 a.balance -= amt ;

                 printf("\n The Amount is Successfully Withdrawn !!");
            }

            found = 1;


        }

        fprintf(temp,"%d %49s %f\n",a.acc_no,a.name,a.balance);
 
        
    }


    if(!found){
        printf("\nAccount not found !!");
        
    }
    
   
    
    fclose(ptr);
    fclose(temp);

     remove("Bank_Data.txt");
    rename("temporary_data.txt","Bank_Data.txt");
    


}



void Check(){
    int acc;
    int found = 0;

    struct Bank_Account a;
    FILE *ptr;
    ptr = fopen("Bank_Data.txt","r");

     if(ptr == NULL){
        printf("\nFile not found!");
        return;
    }

    printf("\nEnter Account n.o:");
    scanf("%d",&acc);


    while(fscanf(ptr,"%d %49s %f",&a.acc_no,a.name,&a.balance) != EOF){

        if(a.acc_no == acc){

            printf("\n Account n.o : %d | Name : %49s | Balance : %f",a.acc_no,a.name,a.balance);

            found = 1;

            break;

        }


    }
    if(!found){
        printf("\nAccount not found !!");

    }
    else{
        printf("\nAccount checked Successfully !!");

    }


    fclose(ptr);

   

}



void view(){

    struct Bank_Account a;


    FILE *ptr;

    ptr = fopen("Bank_Data.txt","r");

       if(ptr == NULL){

        printf("\nNo accounts found! Please create an account first.\n");
        
        return;
    }

    printf("\n The list of account is:");

    while(fscanf(ptr,"%d %49s %f",&a.acc_no,a.name,&a.balance) != EOF){

       printf("\n Account n.o : %d | Name : %49s | Balance : %.2f",a.acc_no,a.name,a.balance);

    }
    

    fclose(ptr);





}

int main(){
    int choice;

    while(1){
        printf("\n-----BANK MANAGEMENT SYSTEM-----\n");
        printf("1.Create Account\n");
        printf("2.Deposite\n");
        printf("3.Withdraw\n");
        printf("4.Check_balance\n");
        printf("5.View all Accounts\n");
        printf("6.exit\n");

        printf("\nEnter choice:");
        scanf("%d",&choice);



        switch(choice){

            case 1:
            create();
            break;

            case 2:
            Deposite();
            break;

            case 3:
            Withdraw();
            break;

            case 4:
            Check();
            break;

            case 5:
            view();
            break;

            case 6:
            exit(0);
            break; 

        }



    }
    return 0;
}
