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
    if (quantidade <= 0)
    {
        return -1;
    }
    float total = 0;
    for (int i = 0; i < quantidade; i++)
    {
        total += aluno[i].nota;
    }
    return total / quantidade;
}

float maiorNota(struct ficha aluno[], int quantidade)
{
    float maior = aluno[0].nota;

    for (int i = 1; i < quantidade; i++)
    {
        if (aluno[i].nota > maior)
        {
            maior = aluno[i].nota;
        }
    }

    return maior;
}

float menorNota(struct ficha aluno[], int quantidade)
{
    float menor = aluno[0].nota;

    for (int i = 1; i < quantidade; i++)
    {
        if (aluno[i].nota < menor)
        {
            menor = aluno[i].nota;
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
    scanf(" %99[^\n]", nome);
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

void estatistica(struct ficha aluno[], int quantidade, int comp[])
{
    float media = mediaDaTurma(aluno, quantidade);

    if (media == -1)
    {
        printf("Você não cadastrou alunos.\n");
        return;
    }

    comparacao(aluno, media, quantidade, comp);

    float maior = maiorNota(aluno, quantidade);
    float menor = menorNota(aluno, quantidade);

    int escolha = 0;
    int pos = 0;
    printf("Você deseja ver a estatistica\n 1.Turma\n 2.Aluno\n");
    scanf("%d", &escolha);
    switch (escolha)
    {
    case 1:
        printf("a média da turma foi: %.2f\n", media);
        printf("a maior nota da turma foi %.2f\n", maior);
        for (int i = 0; i < quantidade; i++)
        {
            if (aluno[i].nota == maior)
            {
                printf("Dos(as) alunos(as):\n%s\n", aluno[i].nome);
            }
        }
        printf("a menor nota da turma foi: %.2f\n", menor);
        for (int i = 0; i < quantidade; i++)
        {
            if (aluno[i].nota == menor)
            {
                printf("Dos(as) alunos(as):\n%s\n", aluno[i].nome);
            }
        }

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
    if (quant <= 0)
    {
        printf("Quantidade inválida.\n");
        return;
    }
    if (*quantidade + quant > MAX)
    {
        printf("Quantidade máxima de alunos excedida.\n");
        return;
    }
    for (int i = 0; i < quant; i++)
    {
        printf("Qual o nome do aluno que você deseja cadastrar?\n");
        scanf(" %99[^\n]", aluno[*quantidade].nome);
        do
        {
            printf("Qual a nota do aluno?\n");
            scanf("%f", &aluno[*quantidade].nota);

            if (aluno[*quantidade].nota < 0 || aluno[*quantidade].nota > 10)
            {
                printf("Nota inválida. Digite uma nota entre 0 e 10.\n");
            }

        } while (aluno[*quantidade].nota < 0 || aluno[*quantidade].nota > 10);
        (*quantidade)++;
    }
}
void mostarAlunos(struct ficha aluno[], int quantidade)
{
    if (quantidade <= 0)
    {
        printf("Não há alunos cadastrados\n");
        return;
    }
    for (int i = 0; i < quantidade; i++)
    {
        printf("%s\n", aluno[i].nome);
    }
}

void alterarNota(struct ficha aluno[], int quantidade)
{
    if (quantidade <= 0)
    {
        printf("Não há alunos cadastrados\n");
        return;
    }
    
    int pos = procurador(aluno, quantidade);
    if (pos == -1)
    {
        printf("Esse aluno não foi cadastrado\n");
    }
    else
    {
        do
        {
            printf("Digite a correção da nota:\n");
            scanf("%f", &aluno[pos].nota);

            if (aluno[pos].nota < 0 || aluno[pos].nota > 10)
            {
                printf("Nota inválida. Digite uma nota entre 0 e 10.\n");
            }

        } while (aluno[pos].nota < 0 || aluno[pos].nota > 10);

        printf("Nota alterada!\n");
    }
}

void excluirAluno(struct ficha aluno[], int *quantidade)
{
    if (*quantidade == 0)
    {
        printf("Não há alunos cadastrados\n");
        return;
    }
    int pos = procurador(aluno, *quantidade);
    if (pos == -1)
    {
        printf("Esse aluno não foi cadastrado\n");
    }
    else
    {
        printf("Aluno %s excluído\n", aluno[pos].nome);
        for (int i = pos; i < *quantidade - 1; i++)
        {
            aluno[i] = aluno[i + 1];
        }
        (*quantidade)--;
    }
}

int main()
{
    SetConsoleOutputCP(CP_UTF8); // Somente para colocar pontuação nos meus textos
    int comp[3] = {0, 0, 0};
    int quantidade = 0;
    int desc = 0;
    int sair = 0;

    struct ficha aluno[MAX];
    while (sair == 0)
    {
        printf("Qual opção deseja selecionar?\n1 - Cadastrar alunos\n2 - Mostrar alunos cadastrados\n3 - Consultar estatísticas\n4 - Alterar nota\n5 - Excluir aluno\n6 - Sair\n");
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
            estatistica(aluno, quantidade, comp);
            break;
        case 4:
            alterarNota(aluno, quantidade);
            break;
        case 6:
            sair++;
            break;
        case 5:
            excluirAluno(aluno, &quantidade);
            break;
        default:
            printf("Opção inválida\n");
            break;
        }
    }
}
