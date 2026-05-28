#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>
#include <wchar.h>
#include <unistd.h>
#include <sys/wait.h>

int bytes(char fileName[]){
    FILE* file_ptr = fopen(fileName, "r");
    if (file_ptr==NULL)
    {
        return 0;
    }
    fseek(file_ptr, 0, SEEK_END);
    int size_inbytes = ftell(file_ptr);
    fclose(file_ptr);
    return size_inbytes;
}

int lines(char fileName[]){
    FILE* file_ptr = fopen(fileName, "r");
    if (file_ptr==NULL)
    {
        return 0;
    }
    int Nlines = 0;
    for (char c = getc(file_ptr);c!=EOF; c=getc(file_ptr))
    {       
        if (c == '\n')
        {
            Nlines++;
        }
    }
    fclose(file_ptr);
    return Nlines;
}

int words(char fileName[]){
    FILE* file_ptr = fopen(fileName, "r");
    if (file_ptr==NULL)
    {
        return 0;
    }
    
    int Nwords = 0;
    int c;
    int in_word = 0;
    while ((c= getc(file_ptr)) != EOF)
    {
        if (isspace(c))
        {
            in_word=0;
        }
        else if (in_word==0)
        {
            in_word=1;
            Nwords++;
        }
    }
    fclose(file_ptr);
    return Nwords;
}

int characters(char fileName[]){
    FILE* file_ptr = fopen(fileName, "r");
    if (file_ptr==NULL)
    {
        return 0;
    }
    int Ncharacters = 0;
    int c;
    while ((c= fgetwc(file_ptr)) != EOF)
    {
        Ncharacters++;
    }
    return Ncharacters;
    fclose(file_ptr);
}

int main(int argc, char* argv[]){
    setlocale(LC_ALL, "");    
    if (argc > 1 && argc < 4){
        if (strcmp(argv[1],"-c")==0)
        {
            printf("%d %s\n", bytes(argv[2]), argv[2]);
        }
        if (strcmp(argv[1], "-l")==0)
        {
            printf("%d %s\n", lines(argv[2]), argv[2]);
        }
        if (strcmp(argv[1], "-w")==0)
        {
            printf("%d %s\n", words(argv[2]), argv[2]);
        }
        if (strcmp(argv[1], "-m")==0)
        {
            printf("%d %s\n",characters(argv[2]), argv[2]);
        }
        
    }
    if (argc>1 && argc <3)
    {
        printf("%d %d %d %s\n",bytes(argv[1]), lines(argv[1]), words(argv[1]), argv[1]);
        
        if (strcmp(argv[1], "-c")==0)
        {
            char c;
            int byte = 0;
            while ((c= getchar()) != EOF)
            {
                byte += sizeof(c);
            }
            printf("%d",byte);
        }
        
    }
    return 0;
}