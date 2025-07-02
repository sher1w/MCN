#include<stdio.h>
#include<string.h>

void xor(char x, char y , int len)
{
    if(x[i]==y[i])
    {
        x[i]=0;
    }else
    {
        x[i]=1;
    }
}

void crc(char generator[], char remainder[], char  data[])
{
    int dlen =strlen(data);
    int glen =strlen(generator);
    char temp[100]
    for(int i =0;i< glen -1;i++)
      temp[i] = data[i]
    for (int i = 0;  i< dlen - glen; i++)
        if(temp[i]==0)
        {
        xor( temp, generator, glen)
        if(i + geln < dlen)
        {for(int j = 0; j< geln ;j++)
            temp[j]= temp[j+1]
        temp[glen -1 ]=data[i+glen]
        }

         strncpy(remainder, temp + 1, genLen - 1); // basically getting the remainder
    remainder[genLen - 1] = '\0';  // esuring that last thing is  0 
}

int main()
{
    char data[100], remainder[100], generator[100] , transmitter[100], recieved[100];
    while(1)
    {printf("Enter choice for 1.trannmit \n 2.reciever \n 3.break");
    scanf("%d,&choice");
    
    if (choice == 1){
    printf("Enter the  data");
    scanf("%s",data);

    printf("Enter the generator \n ")
    scanf("%s",generator

    strcpy(transmitter,data);
    int len = strlen(generator);

    for (int i =0;i< len -1 ;i++)
    strcat(transmiiter,'0');

    crc(generator, reamainder, transmitter)

        }    (case == 2){
    printf("Enter the recieved transmitter");
    scanf("%c",&received[])

    crc(generator, remainder , received);
    if(strchr(remainder,'1')==NULL)
    {
        printf("No error");
    }else
    {
        printf("Wow error present");
    }

    if( remainder =)

    }
    if(choice == 3)
    {
        break ; 
    }
}
}