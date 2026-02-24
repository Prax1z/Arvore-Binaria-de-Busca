#include <stdio.h>
#include <stdlib.h>

typedef struct no
{
    int conteudo;
    struct no *esquerda, *direita;
} no;

typedef struct
{
    no *raiz;
    int quant;
} ArvB;

no* criar_no(int valor) {
    no *novo = (no*)malloc(sizeof(no));
    if (novo == NULL) {
        perror("Falha ao alocar memória para o nó");
        exit(EXIT_FAILURE);
    }
    novo->conteudo = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

no* buscar_menor(no* atual) {
    no* aux = atual;
    while (aux && aux->esquerda != NULL) {
        aux = aux->esquerda;
    }
    return aux;
}

void inserir_iterativo(ArvB *arv, int valor) {
    if (arv->raiz == NULL) {
        arv->raiz = criar_no(valor);
        return;
    }

    no *atual = arv->raiz;
    no *anterior = NULL; 
    
    while (atual != NULL) {
        anterior = atual; 
        if (valor < atual->conteudo) {
            atual = atual->esquerda;
        } else if (valor > atual->conteudo) {
            atual = atual->direita;
        } else {
            printf("\nValor %d ja existe na arvore. Nao inserido.\n", valor);
            return;
        }
    }
    
    no *novo = criar_no(valor);
    
    if (valor < anterior->conteudo) {
        anterior->esquerda = novo;
    } else {
        anterior->direita = novo;
    }
}

no* remover_recursivo(no* raiz_subarvore, int valor) {
    if (raiz_subarvore == NULL) {
        return raiz_subarvore;
    }

    if (valor < raiz_subarvore->conteudo) {
        raiz_subarvore->esquerda = remover_recursivo(raiz_subarvore->esquerda, valor);
    } else if (valor > raiz_subarvore->conteudo) {
        raiz_subarvore->direita = remover_recursivo(raiz_subarvore->direita, valor);
    } else { 
        no* temp = NULL;

        if (raiz_subarvore->esquerda == NULL) {
            temp = raiz_subarvore->direita;
            free(raiz_subarvore);
            return temp; 
        } else if (raiz_subarvore->direita == NULL) {
            temp = raiz_subarvore->esquerda;
            free(raiz_subarvore);
            return temp; 
        }
        
        temp = buscar_menor(raiz_subarvore->direita);
        raiz_subarvore->conteudo = temp->conteudo;
        raiz_subarvore->direita = remover_recursivo(raiz_subarvore->direita, temp->conteudo);
    }

    return raiz_subarvore;
}

void remover(ArvB *arv, int valor) {
    no* no_alvo = arv->raiz;
    char confirmacao = 'n';
    
    while (no_alvo != NULL && no_alvo->conteudo != valor) {
        if (valor < no_alvo->conteudo) {
            no_alvo = no_alvo->esquerda;
        } else {
            no_alvo = no_alvo->direita;
        }
    }
    
    if (no_alvo == NULL) {
        printf("\nValor %d nao encontrado na arvore.\n", valor);
        return;
    }
    
    if (no_alvo->esquerda != NULL && no_alvo->direita != NULL) {
        printf("\nAVISO: O no %d possui subarvores a esquerda e a direita.", valor);
        printf("\nDeseja continuar com a remocao? (y/n): ");
        scanf(" %c", &confirmacao); 
        
        if (confirmacao != 'y' && confirmacao != 'Y') {
            printf("\nRemocao cancelada pelo usuario.\n");
            return;
        }
    }
    
    arv->raiz = remover_recursivo(arv->raiz, valor);
    printf("\nValor %d removido com sucesso.\n", valor);
}

void buscar_pre_ordem(no *raiz) {
    if (raiz != NULL) {
        printf("%d ", raiz->conteudo); 
        buscar_pre_ordem(raiz->esquerda);   
        buscar_pre_ordem(raiz->direita);    
    }
}

void buscar_em_ordem(no *raiz) {
    if (raiz != NULL) {
        buscar_em_ordem(raiz->esquerda);    
        printf("%d ", raiz->conteudo); 
        buscar_em_ordem(raiz->direita);    
    }
}

void buscar_pos_ordem(no *raiz) {
    if (raiz != NULL) {
        buscar_pos_ordem(raiz->esquerda);   
        buscar_pos_ordem(raiz->direita);    
        printf("%d ", raiz->conteudo); 
    }
}

int main()
{
    int op_menu, op_imprimir, valor;
    ArvB arv;
    arv.raiz = NULL; 

    do
    {
        printf("\n--- MENU Arvore Binaria de busca ---\n");
        printf("0 - Sair\n1 - Inserir\n2 - Imprimir\n3 - Remover No\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &op_menu);

        switch (op_menu)
        {
        case 0:
            printf("\nSaindo...\n");
            break;

        case 1:
            printf("\nDigite um valor para inserir: ");
            scanf("%d", &valor);
            inserir_iterativo(&arv, valor); 
            break;

        case 2:
            printf("\n--- MENU IMPRESSAO ---\n");
            printf("1 - Pre-Ordem\n");
            printf("2 - Em Ordem\n");
            printf("3 - Pos-Ordem\n");
            printf("Escolha o tipo de impressao: ");
            scanf("%d", &op_imprimir);
            
            printf("\nResultado da impressao:\n");
            switch (op_imprimir) {
                case 1:
                    buscar_pre_ordem(arv.raiz);
                    break;
                case 2:
                    buscar_em_ordem(arv.raiz);
                    break;
                case 3:
                    buscar_pos_ordem(arv.raiz);
                    break;
                default:
                    printf("Opcao de impressao invalida.\n");
            }
            printf("\n");
            break;

        case 3:
            printf("\nDigite o valor do no que deseja remover: ");
            scanf("%d", &valor);
            remover(&arv, valor); 
            break;

        default:
            printf("\nOpcao invalida...\n");
            break;
        }
    } while (op_menu != 0);

    return 0; 
}