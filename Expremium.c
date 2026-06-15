#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define Tam 3

typedef struct{
    int RA;
    char nome[30];
    float notas[3];
    int frequencia;
} Aluno;

void ImprimeMenu();
void InsereAluno(Aluno[],int,int); //Da um aluno(um struct dentro de um vetor),n=qtd de pessoas,RA
int BuscaRA(Aluno[],int,int);      //Da um aluno(um struct dentro de um vetor),n=qtd de pessoas,RA
int Ordem(Aluno[],int,int);        //idem
void MoveItem(Aluno[],int,int);    //aluno,qtd e ordem
void ImprimeTurma(Aluno[],int);    //Da um aluno(um struct dentro de um vetor),n=qtd de pessoas
void VisualizaAluno(Aluno[],int,int);  //Da um aluno , dentro da lista de alunos e o RA
void AlteraAluno(Aluno[],int,int);
void ApagaAluno(Aluno[],int,int);

/* Coisas a serem notadas sobre o programa:
O n eh vinculado a qtd dentro das funcoes, mas tem caracteristicas dintintas pelo funcionamento em cada uma.
Na main ele funciona como quantidade nominal de uma turma, quantidade de itens, no sistema decimal, comeca a contagem
no 1 ate a o n (qtd de elementos). Ja dentro da func inserealuno ele funciona como indice, pois e usado sempre o n 
antes de sofrer o aumento. Nas demais ele eh qtd nominal assim como na main
*/
int main(){
    int op=0;
    Aluno turmaLP[Tam];
    int n=0/*qtd de alunos na turma, inicia com 0*/,RA;
    while(op!=6){
        // Linha para limpar o console antes de imprimir o menu novamente
        ImprimeMenu();
        scanf("%d", &op);
        switch(op){
            case 1:
                if(n==Tam){
                    printf("Turma Lotada!");
                    break;
                }
                else{
                    printf("Digite RA:");
                    scanf("%d",&RA);
                    while(RA==0){
                        printf("Numero invalido para RA:");
                        scanf("%d",&RA);
                    }
                    if(!BuscaRA(turmaLP,n,RA)){
                        char novoaluno='s'; //Para colocar opcao de novo aluno se der tempo
                        InsereAluno(turmaLP,n,RA);
                        n++;
                        break;
                    }
                    else{
                        printf("RA ja existe.\n");
                        break;
                    }
                }
            case 2:
                if(n==0){
                    printf("Turma vazia!\n\n");
                    break;
                }
                else{
                    ImprimeTurma(turmaLP,n);
                    break;
                }
            case 3:
                if(n==0){
                    printf("Turma vazia!\n\n");
                    break;
                }
                else{
                    printf("Digite RA:");
                    scanf("%d",&RA);
                    while(RA==0){
                        printf("Numero invalido para RA:");
                        scanf("%d",&RA);
                    }
                    if(BuscaRA(turmaLP,n,RA)){
                        VisualizaAluno(turmaLP,n,RA);
                        break;
                    }
                    else{
                        printf("Aluno nao cadastrado!\n");
                        break;
                    }
                }
            case 4:
                if(n==0){
                    printf("Turma vazia!\n\n");
                    break;
                }
                else{
                    printf("Digite RA:");
                    scanf("%d",&RA);
                    while(RA==0){
                        printf("Numero invalido para RA:");
                        scanf("%d",&RA);
                    }    
                    if(BuscaRA(turmaLP,n,RA)){
                        AlteraAluno(turmaLP,n,RA);
                        break;
                    }
                    else{
                        printf("Aluno nao cadastrado!\n");
                        break;
                    }
                    break;
                }
            case 5:
                if(n==0){
                    printf("Turma vazia!\n\n");
                    break;
                }else{
                    printf("Digite RA:");
                    scanf("%d",&RA);
                    while(RA==0){
                        printf("Numero invalido para RA:");
                        scanf("%d",&RA);
                    }    
                    if(BuscaRA(turmaLP,n,RA)){
                        ApagaAluno(turmaLP,n,RA);
                        n--;                     // se houver implementacao de novo aluno o n-- deve ficar no mesmo nivel que a iteracao
                        break;
                    }
                    else{
                        printf("Aluno nao cadastrado!\n");
                        break;
                    }
                }
            case 6:
                printf("Adeus");
                break;
            default:
                printf("\nOpcao incorreta");
                break;
        }
    }

    return 0;
}

void ImprimeMenu(){
    printf("Menu:\n");
    printf("1.Inserir Aluno\n");
    printf("2.Imprimir Turma\n");
    printf("3.Visualizar aluno\n");//buscar por RA
    printf("4.Alterar dados aluno\n");
    printf("5.Remover Aluno\n");
    printf("6.Sair\n\n");
    printf("Opcao: ");
}

int BuscaRA(Aluno turma[],int qtd,int RA){
    for(int i=0;i<qtd;i++){
        if(RA==turma[i].RA)
            return 1;
    }
    return 0;
}

int Ordem(Aluno turma[],int qtd,int RA){
    for(int ordem=0;ordem<qtd;ordem++)
        if(RA==turma[ordem].RA)
            return ordem;         //ordem eh a ordem(pos na fila) do aluno no vetor de tipos Aluno ordem eh um variavel que traz o indice de um vetor
        
}

void InsereAluno(Aluno turma[],int qtd, int RA){
    turma[qtd].RA=RA;
    printf("Digite o nome:");
    getchar(); //fica o <\n> aqui, por isso o getchar
    fgets(turma[qtd].nome,sizeof(turma[qtd].nome),stdin);
    turma[qtd].nome[strlen(turma[qtd].nome)-1]='\0';
    for(int i=0; i<3;i++){
        printf("Digite Nota %d: ",i+1);
        scanf("%f", &turma[qtd].notas[i]);
    }
    printf("Frequencia:");
    scanf("%d", &turma[qtd].frequencia);
}

void ImprimeTurma(Aluno turma[], int qtd){
    for(int i=0;i<qtd;i++){
        printf("RA: %d\n",turma[i].RA);
        printf("Nome: %s\n",turma[i].nome);
        printf("Notas : ");
        for(int j=0;j<3;j++){
            printf("%.2f\t",turma[i].notas[j]);
        }
        printf("\nFrequencia: %d\n\n",turma[i].frequencia);
    }
}

void VisualizaAluno(Aluno turma[],int qtd,int RA){
    int ordem;
    ordem=Ordem(turma, qtd, RA);                  // poderia chamar todas as vezes, mas como posso fazer isso uma vez so, declaro var que recebe func ordem
    printf("Nome: %s\n",turma[ordem].nome);
    printf("Notas : ");
    for(int i=0;i<3;i++){
        printf("%.2f\t",turma[ordem].notas[i]);
    }
    printf("\nFrequencia: %d\n\n",turma[ordem].frequencia);
}

void AlteraAluno(Aluno turma[],int qtd,int RA){   //Aqui a unica opcao sera de trocar tudo, caso eu queira trocar algo. Poderia ser feita uma verificacao antes de cada item para trocar oitem isoladamente
    int ordem=Ordem(turma, qtd, RA);
    printf("Nome cadatrado: %s \nDigite novo nome: ",turma[ordem].nome);
    getchar();
    fgets(turma[ordem].nome,sizeof(turma[ordem].nome),stdin);
    turma[ordem].nome[strlen(turma[ordem].nome)-1]='\0';
    for(int i=0; i<3;i++){
        printf("Nota %d anterior : %.2f\n",i+1,turma[ordem].notas[i]);
        printf("Nova nota %d: ",i+1);
        scanf("%f", &turma[ordem].notas[i]);
    }
    printf("Frequencia anterior:%d\n",turma[ordem].frequencia);
    printf("Frequencia atualizada: ");
    scanf("%d", &turma[ordem].frequencia);
    /*Chamada pra imprimir td mundo de novo*/
    printf("\nAtualizacao do RA: %d\n",turma[ordem].RA);
    printf("Nome: %s\n",turma[ordem].nome);
    printf("Notas : ");
    for(int i=0;i<3;i++){
        printf("%.2f\t",turma[ordem].notas[i]);
    }
    printf("\nFrequencia: %d\n\n",turma[ordem].frequencia);

}

void ApagaAluno(Aluno turma[],int qtd,int RA){
    /*Inserir mostra dos dados a serem apagados*/
    int ordem=Ordem(turma,qtd,RA);
    printf("RA: %d\n",turma[ordem].RA);
    printf("Nome: %s\n",turma[ordem].nome);
    printf("Notas : ");
    for(int i=0;i<3;i++){
        printf("%.2f\t",turma[ordem].notas[i]);
    }
    printf("\nFrequencia: %d\n\n",turma[ordem].frequencia);
    MoveItem(turma,qtd,ordem);
    turma[qtd].RA=0;
    turma[qtd].nome[0]='\0';
    for(int i=0; i<3;i++){
        turma[qtd].notas[i]=0;
    }
    turma[qtd].frequencia=0;
    
}

void MoveItem(Aluno turma[],int qtd, int ordem){
    for(int i=ordem;i<qtd-1;i++){     //aqui o qtd tem que ser usado como indice, pois deve ir ate o penultimo indice do vetor 
        turma[i].RA=turma[i+1].RA;
        /* A respeito do prox item eh um variante strcopy, recebe 2 strings a que vai ser apagada na pos ordem
        e a prox. O for tem tamanho <(vai ate a ultima pos dela) a prox(ordem+1)
        Ele traz as letras da prox pra anterior e coloca um \0 no final   */
        for(int h=0;h<strlen(turma[i+1].nome);h++){
            turma[i].nome[h]=turma[i+1].nome[h];
        }
        turma[i].nome[strlen(turma[i].nome)]='\0';
        for(int j=0;j<3;j++){
            turma[i].notas[j]=turma[i+1].notas[j];
        }
        turma[i].frequencia=turma[i+1].frequencia;   
    }
}