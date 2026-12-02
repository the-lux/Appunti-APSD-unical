#include <stdio.h>
#include <stdlib.h>

 
int main(int argc, char** argv)
{
    
    
    FILE* f;
    if (argc>2)
        f=fopen(argv[2], "wb");
    else
        f=fopen("stored", "wb");
    int size = atoi(argv[1]);
    // for (int i = 0; i < size; i++)
    // {
    //     int num = rand()%500;
    //     printf("%d\n",num);
    //     fwrite(&num,sizeof(int),1,f);
    // }
    
    for (int i = 0; i < size/2; i++)
    {
        printf("%d\n",i);
        fwrite(&i,sizeof(int),1,f);
    }
    for (int i = size/2+500; i >=500; i--)
    {
        printf("%d\n",i);
        fwrite(&i,sizeof(int),1,f);
    }
    fclose(f);
    
}
