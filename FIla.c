#include<stdio.h>
#include<stdlib.h>

typedef struct No {
    int valor;           
    struct No *proximo; 
} No;

typedef struct {
    No *inicio;  
    No *fim;      
} Fila;

void inicializaFila(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
    printf("Fila inicializada.\n");
}

int EstaVazia(Fila *f) {
    return (f->inicio == NULL);
}

int front(Fila *f) {
    if (EstaVazia(f)) {
        printf("Fila vazia, nao e possivel acessar o elemento da frente.\n");
        return -1;
    }

    return f->inicio->valor;
}

void enqueue(Fila *f, int valor) {
    No *novoNo = (No*) malloc(sizeof(No));
    if (novoNo == NULL) {
        printf("Erro ao alocar memoria para o novo no.\n");
        exit(1);
    }

    novoNo->valor = valor;
    novoNo->proximo = NULL; 

    if (EstaVazia(f)) {
        f->inicio = novoNo;
        f->fim = novoNo;
    } else {
        f->fim->proximo = novoNo;
        f->fim = novoNo;
    }
    
    printf("Inserido o elemento %d\n", valor);
}

int dequeue(Fila *f) {
    if (EstaVazia(f)) {
        printf("Fila vazia, nao e possivel remover elementos\n");
        return -1;
    }

    No *noRemover = f->inicio;

    int valorRemovido = noRemover->valor;

    f->inicio = f->inicio->proximo;

    if (f->inicio == NULL) {
        f->fim = NULL;
    }

    free(noRemover);
    
    printf(" Removido o elemento %d\n", valorRemovido);
    return valorRemovido;
}

void liberarFila(Fila *f) {
    No *atual = f->inicio;
    No *proximo;
    
    while (atual != NULL) {
        proximo = atual->proximo; 
        free(atual);             
        atual = proximo;         
    }

    f->inicio = NULL;
    f->fim = NULL;
    printf("Memoria da fila liberada.\n");
}


int main() {
    Fila f;
   
    inicializaFila(&f);
  
    enqueue(&f, 10);
    enqueue(&f, 20);
    enqueue(&f, 30);

    printf("Elemento na frente da fila: %d\n", front(&f)); 
    
    printf("\n Teste de Remocao\n");
 
    int val1 = dequeue(&f); 

    printf("Elemento na frente da fila apos remocao: %d\n", front(&f)); 
    
    int val2 = dequeue(&f); 
    int val3 = dequeue(&f);

    printf("Valor 1 removido: %d\n", val1);
    printf("Valor 2 removido: %d\n", val2);
    printf("Valor 3 removido: %d\n", val3);

    printf("\n Tentando remover de fila vazia \n");
    dequeue(&f);

    liberarFila(&f);
    
    return 0;
}
