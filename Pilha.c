#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int dado;
    struct No *proximo;
} No;

typedef struct {
    No *topo;
    int tamanho;
} Pilha;

void inicializarPilha(Pilha *p) {
    p->topo = NULL;
    p->tamanho = 0;
}

int isEmpty(Pilha *p) {
    return p->topo == NULL;
}

void push(Pilha *p, int valor) {
    No *novoNo = (No*)malloc(sizeof(No));
   
    if (novoNo == NULL) {
        printf("Erro: Falha na alocação de memória!\n");
        return;
    }
   
    novoNo->dado = valor;
    novoNo->proximo = p->topo;
   
    p->topo = novoNo;
    p->tamanho++;
   
    printf("Elemento %d empilhado com sucesso!\n", valor);
}

int pop(Pilha *p) {
    if (isEmpty(p)) {
        printf("Erro: Pilha vazia! Não é possível desempilhar.\n");
        return -1;
    }
   
    No *noRemovido = p->topo;
    int valor = noRemovido->dado;
   
    p->topo = noRemovido->proximo;
    free(noRemovido);
    p->tamanho--;
   
    printf("Elemento %d desempilhado com sucesso!\n", valor);
    return valor;
}

int peek(Pilha *p) {
    if (isEmpty(p)) {
        printf("Pilha vazia! Não há elemento no topo.\n");
        return -1;
    }
   
    return p->topo->dado;
}

int tamanho(Pilha *p) {
    return p->tamanho;
}

void exibirPilha(Pilha *p) {
    if (isEmpty(p)) {
        printf("Pilha vazia!\n");
        return;
    }
   
    printf("Pilha (topo → base): ");
    No *atual = p->topo;
   
    while (atual != NULL) {
        printf("%d", atual->dado);
        if (atual->proximo != NULL) {
            printf(" → ");
        }
        atual = atual->proximo;
    }
    printf("\n");
}

void destruirPilha(Pilha *p) {
    printf("Liberando memória da pilha...\n");
   
    while (!isEmpty(p)) {
        pop(p);
    }
   
    printf("Memória liberada com sucesso!\n");
}

int main() {
    Pilha minhaPilha;
    inicializarPilha(&minhaPilha);
   
    printf("=== PILHA COM LISTA ENCADEADA ===\n\n");
   
    printf("1. Empilhando elementos:\n");
    push(&minhaPilha, 10);
    push(&minhaPilha, 20);
    push(&minhaPilha, 30);
   
    printf("\n2. Estado atual da pilha:\n");
    exibirPilha(&minhaPilha);
    printf("Tamanho da pilha: %d\n", tamanho(&minhaPilha));
    printf("Elemento no topo: %d\n", peek(&minhaPilha));
   
    printf("\n3. Desempilhando elementos:\n");
    int valor1 = pop(&minhaPilha);
    int valor2 = pop(&minhaPilha);
   
    printf("\n4. Estado após desempilhar:\n");
    exibirPilha(&minhaPilha);
    printf("Tamanho da pilha: %d\n", tamanho(&minhaPilha));
   
    printf("\n5. Empilhando mais elementos:\n");
    push(&minhaPilha, 40);
    push(&minhaPilha, 50);
   
    printf("\n6. Estado final:\n");
    exibirPilha(&minhaPilha);
    printf("Tamanho da pilha: %d\n", tamanho(&minhaPilha));
    printf("Elemento no topo: %d\n", peek(&minhaPilha));
   
    printf("\n7. Testando pilha vazia:\n");
    pop(&minhaPilha);
    pop(&minhaPilha);
    pop(&minhaPilha);
    pop(&minhaPilha); 

    destruirPilha(&minhaPilha);
   
    return 0;
}
