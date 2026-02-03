#include <stdio.h>

#define NAME_MAX_SIZE 10
#define CLASS_NAME_MAX_SIZE 50
#define MAX_NUMBER_OF_CHARACTERS_ON_LIST 3


typedef struct{
    char name[NAME_MAX_SIZE],
        class[CLASS_NAME_MAX_SIZE];
    int attack,
        defense;
}CharacterSheet;

void clearBuffer()
{
    int c;
    while((c= getchar()) != '\n' && c!=EOF);
}
void resetCharacters(CharacterSheet *character){
    character->name[0]='\0';
    character->class[0]='\0';
    character->attack=0;
    character->defense=0;
}

//Codigo reaproveitado do exercicio anterio
void stringSanitizer(int stringSize, char *stringToSanitize)
{
    for(int i=0; i < stringSize;i++) 
    {
        if(stringToSanitize[i]=='\n')
        {
            stringToSanitize[i]='\0';
            break;
        }
    }
}

void printTheCharacter(CharacterSheet character)
{
    printf("___FICHA DE PERSONAGE___\n");
    printf("[%s]-Class:%s\n", character.name, character.class);
    printf("\tAttack: %d \n\tDefense: %d \n", character.attack, character.defense);
}

void createTheCharacter(CharacterSheet *character)
{
    printf("Greetings Player\n please introduce:\n\tThe characters Name:");fgets(character->name, NAME_MAX_SIZE, stdin);
    stringSanitizer(NAME_MAX_SIZE, character->name);
    printf("\tThe Character\'s Class:");fgets(character->class, CLASS_NAME_MAX_SIZE,stdin);
    stringSanitizer(CLASS_NAME_MAX_SIZE, character->class);
    printf("\tThe Character\'s Attack Points: ");scanf(" %d", &character->attack);
    printf("\tThe Character\'s Defense Points: ");scanf(" %d", &character->defense);

    clearBuffer();
}



void menu(CharacterSheet *listOfCharcters)
{
    int selectedOption = 0;
    do{
        printf("Greetings Fellow User, o que deseja fazer:\n\t ");
        printf("1 - introduzir um charcter,\n\t2-listar os Personagens\n\t3-Quem é o mais forte\n\t0 - sair\n");
        printf(" introduza a opção:");scanf(" %d",&selectedOption);

        switch (selectedOption) {
            case 1:{
                int selectedCharacter = 0;
                printf("Estes são os personagens salvos:\n");
                for (int i = 0; i<MAX_NUMBER_OF_CHARACTERS_ON_LIST; i++) {
                    printf("\t%d-[%s]\n",i+1,listOfCharcters[i].name);
                }
                printf("Qual desenja modificar:");scanf(" %d",&selectedCharacter);clearBuffer();
                printf("Para criar o personagem siga as intruções:\n");

                if(selectedCharacter>0 && selectedCharacter<4){createTheCharacter(&listOfCharcters[selectedCharacter-1]);}
            }break;
            case 2:{
                for(int i = 0; i<MAX_NUMBER_OF_CHARACTERS_ON_LIST;i++)
                {
                    if(listOfCharcters[i].name[0]!='\0'){
                        printTheCharacter(listOfCharcters[i]);
                    }
                }
            }break;
            case 3:{
               CharacterSheet *strongest= &listOfCharcters[0];//armazenar o character que está na posição 0 da lista de characters

                for (int i = 0; i< MAX_NUMBER_OF_CHARACTERS_ON_LIST; i++) {
                    if(strongest->attack<listOfCharcters[i].attack)
                    {
                        strongest=&listOfCharcters[i];
                    }
                }
                printf("The strongest Character Is: \n");
                printTheCharacter(*strongest);

            }break;
        } 
    }while (selectedOption != 0);
}


int main(){
   
    /*
     * Duvidas:
     *  Duvidas sobre o porque de usarmos  -> na função createTheCharacter
     *  o a diferença entre mandar um resetCharacters(&nomeDaVariavel) e resetCharacters(nomeDaVariavel);
     *  como posso melhorar este codigo?
     *  exagerei na complexidade?
     */
    CharacterSheet listOfCharacter[MAX_NUMBER_OF_CHARACTERS_ON_LIST];
    for(int i = 0; i<MAX_NUMBER_OF_CHARACTERS_ON_LIST;i++)
    {
        resetCharacters(&listOfCharacter[i]);
    }
    menu(listOfCharacter);
    return 0;
}
