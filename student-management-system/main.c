#include <stdio.h>
#include <windows.h>
#include <string.h>
#define MAX 100
struct ficha
{
    char nome[100];
    float nota;
    char situacao[MAX];
};

float mediaDaTurma(struct ficha aluno[], int quantidade)
{
    float total = 0;
    for (int i = 0; i < quantidade; i++)
    {
        total += aluno[i].nota;
    }
    return total / quantidade;
}

float maiorNota(struct ficha aluno[], int quantidade, char nomemaior[100])
{
    float maior = aluno[0].nota;
    strcpy(nomemaior, aluno[0].nome);

    for (int i = 1; i < quantidade; i++)
    {
        if (maior < aluno[i].nota)
        {
            maior = aluno[i].nota;
            strcpy(nomemaior, aluno[i].nome);
        }
        else if (aluno[i].nota == maior) // Empate: adiciona o nome junto
        {
            strcat(nomemaior, ", ");
            strcat(nomemaior, aluno[i].nome);
        }
    }
    return maior;
}

float menorNota(struct ficha aluno[], int quantidade, char nomemenor[100])
{
    float menor = aluno[0].nota;
    strcpy(nomemenor, aluno[0].nome);

    for (int i = 1; i < quantidade; i++)
    {
        if (menor > aluno[i].nota)
        {
            menor = aluno[i].nota;
            strcpy(nomemenor, aluno[i].nome);
        }
        else if (aluno[i].nota == menor) // Empate: adiciona o nome junto
        {
            strcat(nomemenor, ", ");
            strcat(nomemenor, aluno[i].nome);
        }
    }
    return menor;
}

void comparacao(struct ficha aluno[], float media, int quantidade, int comp[])
{
    comp[0] = 0;
    comp[1] = 0;
    comp[2] = 0;

    for (int i = 0; i < quantidade; i++)
    {
        if (aluno[i].nota < media)
        {
            strcpy(aluno[i].situacao, "Abaixo da média");
            comp[1] += 1;
        }
        else if (aluno[i].nota == media)
        {
            strcpy(aluno[i].situacao, "Na média");
            comp[2] += 1;
        }

        else
        {
            strcpy(aluno[i].situacao, "Acima da média");
            comp[0] += 1;
        }
    }
}

int procurador(struct ficha aluno[], int quantidade)
{
    int i = 0;
    char nome[100];
    printf("Digite o nome do aluno que deseja\n");
    scanf(" %[^\n]", nome);
    while (i < quantidade)
    {
        if (strcmp(nome, aluno[i].nome) == 0)
        {
            return i;
        }
        else
        {
            i++;
        }
    }
    return -1;
}

void estatistica(struct ficha aluno[], int pos, int quantidade, char nomemaior[100], char nomemenor[100], int comp[], float media)
{
    media = mediaDaTurma(aluno, quantidade);
    comparacao(aluno, media, quantidade, comp);
    float maior = maiorNota(aluno, quantidade, nomemaior);
    float menor = menorNota(aluno, quantidade, nomemenor);
    int escolha = 0;
    printf("Você deseja ver a estatistica\n 1.Turma\n 2.Aluno\n");
    scanf("%d", &escolha);
    switch (escolha)
    {
    case 1:
        printf("a média da turma foi: %.2f\n", media);
        printf("a maior nota da turma foi %.2f do(a) aluno(a) %s\n", maior, nomemaior);
        printf("a menor nota da turma foi: %.2f do(a) aluno(a) %s\n", menor, nomemenor);
        printf("Você teve %d acima da média, %d na média e %d abaixo da média\n", comp[0], comp[2], comp[1]);
        break;

    case 2:
        escolha = 0;
        pos = procurador(aluno, quantidade);
        if (pos == -1)
        {
            printf("Esse aluno não foi cadastrado\n");
        }
        else
        {
            printf("Qual estatística você deseja visualizar?\n1. Nota\n2. Situação\n");
            scanf("%d", &escolha);
            switch (escolha)
            {
            case 1:
                printf("%.2f\n", aluno[pos].nota);
                break;
            case 2:
                printf("%s\n", aluno[pos].situacao);
                break;
            default:
                printf("Opção inválida.\n");
                break;
            }
            pos = 0;
        }
        break;
    default:
        break;
    }
}

void cadastrar(struct ficha aluno[], int *quantidade)
{
    int quant = 0;
    printf("Quantos alunos você deseja cadastrar?\n");
    scanf("%d", &quant);
    for (int i = 0; i < quant; i++)
    {
        printf("Qual o nome do aluno que você deseja cadastrar?\n");
        scanf(" %[^\n]", aluno[*quantidade].nome);
        printf("Qual a nota do aluno que você deseja cadastrar?\n");
        scanf("%f", &aluno[*quantidade].nota);
        printf("--------------------------------------------\n");
        (*quantidade)++;
    }
}
void mostarAlunos(struct ficha aluno[], int quantidade)
{
    for (int i = 0; i < quantidade; i++)
    {
        printf("%s\n", aluno[i].nome);
    }
}

void alterarNota(struct ficha aluno[], int pos, int quantidade)
{
    pos = procurador(aluno, quantidade);
    if (pos == -1)
    {
        printf("Esse aluno não foi cadastrado\n");
    }
    else
    {
        printf("Digite a correção da nota:\n");
        scanf("%f", &aluno[pos].nota);
        printf("Nota alterada!");
        pos = 0;
    }
}

int main()
{
    SetConsoleOutputCP(CP_UTF8); // Somente para colocar pontuação nos meus textos
    int comp[3] = {0, 0, 0};
    int quantidade = 0;
    char nomemenor[100];
    char nomemaior[100];
    int desc = 0;
    int pos = 0;
    int sair = 0;
    float media = 0;

    struct ficha aluno[MAX];
    while (sair == 0)
    {
        printf("Qual opção deseja selecionar?\n1 - Cadastrar alunos\n2 - Mostrar alunos cadastrados\n3 - Consultar estatísticas\n4 - Alterar nota\n5 - Sair\n");
        scanf("%d", &desc);

        switch (desc)
        {
        case 1:
            cadastrar(aluno, &quantidade);
            break;
        case 2:
            mostarAlunos(aluno, quantidade);
            break;
        case 3:
            estatistica(aluno, pos, quantidade, nomemaior, nomemenor, comp, media);
            break;
        case 4:
            alterarNota(aluno, pos, quantidade);
            break;
        case 5:
            sair++;
            break;
        default:
            printf("Opção inválida\n");
            break;
        }
    }
}
    