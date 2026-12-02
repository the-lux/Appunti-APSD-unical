#include <stdio.h>
#include <stdlib.h>

 
int main(int argc, char** argv)
{
    
    FILE* f;
    if (argc>1)
        f=fopen(argv[1], "rb");
    else
        f=fopen("stored", "rb");
    fseek(f,0,SEEK_END);
    int size = ftell(f)/sizeof(int);
    rewind(f);
    
    int vet[size];
    fread(&vet,sizeof(int)*size,1,f);
    fclose(f);
    
    for (int i = 0; i < size; i++)
        printf("%d\n",vet[i]);
    
}
