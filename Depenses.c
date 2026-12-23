#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

char **Categories = NULL;

typedef struct{
    size_t argc;
    char** argv;
}args;


char* ConstructString();
void DestroyString(char** string);
void HandleInput();
void NormlizeString(char* string);
void DrawMainMenu();
void DispatchCommand(char *command);
bool Trim(char** string);
args FreeThatBitch(char **argv, size_t argc);
args StringToArgs(char* string);


void HandleShowCmd(args arguments)
{
    printf("Planned to show your purchase history\n");
}
void HandleIncomeCmd(args arguments)
{
    printf("Add a lil something to your income\n");
}
void HandleSpentCmd(args arguments)
{
    printf("Planned to add something you spent\n");
}
void HandleClearCmd(args arguments)
{
    system("clear");
}
void HandleExitCmd(args arguments)
{
    exit(0);
}

//============================================================================================================
const size_t MAX_COMMAND_BUFFER_SIZE = 255;

typedef struct{
    char command_syntax[255];
    size_t argument_count;
    void (*function)(args arguments);
}command_data;

const size_t NO_OF_COMMANDS = 5;
const command_data COMMANDS[] = 
{
    {"PHISTORY", 0, HandleShowCmd}, 
    {"INCOME", 1, HandleIncomeCmd}, 
    {"SPENT", 2, HandleSpentCmd}, 
    {"CLEAR", 0, HandleClearCmd}, 
    {"EXIT", 0, HandleExitCmd}
};
//============================================================================================================

//Make it work stage:: not optimized at all
int main(){
    while(1){
        printf("$user>");
        char* command = ConstructString();
        DispatchCommand(command);
    }
}

void DispatchCommand(char *command)
{   
    NormlizeString(command);
    args arguments = StringToArgs(command);

    if(arguments.argc == 0)
        return;

    for(size_t i = 0; i < NO_OF_COMMANDS; i++)
    {
        if(!strcmp(arguments.argv[0], COMMANDS[i].command_syntax)){
            COMMANDS[i].function(arguments);
            return;
        }
    }
    printf("unrecognized command: %s\n", arguments.argv[0]);
}

args StringToArgs(char* string){
    
    args arguments = {0, NULL};

    if(!Trim(&string))
        return arguments;

    //Break down the string into an array or arguments

    size_t argc = 0;
    char **argv = (char**)malloc(sizeof(char*));
    if(argv == NULL)
        return arguments;
    
    while(1)
    {
        //Argc starts as an index and ends as a size
        *(argv + argc) = (char*)malloc(sizeof(char));
        if(*(argv + argc) == NULL)
            return FreeThatBitch(argv, argc);

        int size = 0;
        while(*string != '\0' && *string != ' ')
        {
            *(*(argv + argc) + size) = *string;
            size ++;
            string ++;

            char *temp = realloc(*(argv + argc), (size + 1)*sizeof(char));//will automatically free the current string if the operation fails
            if(temp == NULL)
                return FreeThatBitch(argv, argc); //free everything and cancel the operations
            *(argv + argc) = temp;
        }
        *(*(argv + argc) + size) = '\0';
        argc++;

        if(!Trim(&string))
            break;

        char** temp = realloc(argv, (argc+1)*sizeof(char*));
        if(temp == NULL)
            return FreeThatBitch(argv, argc - 1);
        argv = temp;
    }

    arguments.argc = argc;
    arguments.argv = argv;
    return arguments;
}

args FreeThatBitch(char **argv, size_t argc){
    for(int i = 0; i <= argc; i++)//skips if argc = 0 -- means that there's nothing before it
        free(*(argv + argc));
    
    free(argv);
    args arguments = {0, NULL};
    return arguments;
}

bool Trim(char** string){
    int i = 0;
    while(**string != '\0' && **string == ' ') 
        (*string)++;

    if(**string == '\0')
        return false;
    
    return true;
}

//simple stupid memory manager
char* ConstructString(){
    int c, i = 0;
    char* cat = (char*)malloc((i+1)*sizeof(char));
    if(cat == NULL)
        return NULL;

    while((c=getchar()) != '\n' && c != EOF)
    {
        *(cat+i) = (char)c;
        i++;
        char* temp = realloc(cat, (i+1)*sizeof(char));


        //if fails, cancel the operation
        if(temp == NULL){
            free(cat);
            return NULL;
        }

        cat = temp;
    }
    *(cat+i) = '\0';
    return cat;
}


void DestroyString(char** string){
    free(*string);
    *string = NULL;
    return;
}

void NormlizeString(char* string){
    int i=0;
    while(*(string+i) != '\0')
    {
        if( *(string + i) >= 'a' && *(string+ i) <= 'z' ) {*(string + i) = *(string + i) - 'a' + 'A';}
        i++;
    }
}

void DrawMainMenu(){

}