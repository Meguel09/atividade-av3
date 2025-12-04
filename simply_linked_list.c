#include <stdlib.h>
#include <stdio.h>


typedef struct element {
    char value;
    struct element *next; 
    struct element *previous; 
} Element;

typedef struct list {
    Element *head;  
    int size;      
} List;

List* start();
void add(List *l, char character);
char get(List *l, int position);
void set(List *l, int position, char character);
char delete(List *l, int position);
int size(List *l);
int empty(List *l);
void print(List *l);
void destroy(List *l);

List* start() {
    List *l = (List*)malloc(sizeof(List));
    if (l == NULL) {
        fprintf(stderr, "Erro ao alocar memória para a lista.\n"); 
        return NULL;
    }
    l->head = NULL;
    l->size = 0;    
    return l;
}

int size(List* l) {
    if (l == NULL) return 0;
    return l->size;
}

int empty(List* l) {
    if (l == NULL) return 1; 
    return l->size == 0;
}

void print(List *l) {
    if (l == NULL || empty(l)) {
        printf("Lista (Tam: 0): NULL\n");
        return;
    }

    Element *current = l->head;
    printf("Lista (Tam: %d): NULL <- ", l->size);
    while (current != NULL) {
        printf("%c", current->value);
        if (current->next != NULL) {
            printf(" <-> ");
        }
        current = current->next;
    }
    printf(" -> NULL\n");
}


void destroy(List *l) {
    if (l == NULL) return;

    Element *current = l->head;
    Element *next;

    while (current != NULL) {
        next = current->next;
        free(current); 
        current = next;
    }

    free(l);
}

void add(List *l, char character) {
    if (l == NULL) return;

    
    Element *e = (Element*)malloc(sizeof(Element));
    if (e == NULL) 
        return; 

    e->value = character;
    e->previous = NULL;
    e->next = l->head; 

    
    if (l->head != NULL) {
        l->head->previous = e;
    }
    l->head = e; 
    l->size++;
}

char get(List *l, int position) {
    if (l == NULL || empty(l)) {
        printf("Lista vazia.\n");
        return '\0';
    }

    if (position > l->size || position <= 0) {
        printf("Posição inválida!\n");
        return '\0';
    }

    Element* current = l->head;
    for (int i = 1; i < position; i++) {
        if (current == NULL) return '\0';
        current = current->next;
    }

    if (current != NULL) {
        return current->value;
    }
    
    return '\0';
}


void set(List *l, int position, char character) {
    if (l == NULL || empty(l)) {
        printf("Lista vazia. Set não permitido!\n");
        return;
    }

    if (position > l->size || position <= 0) {
        printf("Posição inválida!\n");
        return;
    }

    
    Element* current = l->head;
    for (int i = 1; i < position; i++) {
        if (current == NULL) return; 
        current = current->next;
    }

    if (current != NULL) {
        current->value = character;
    }
}

char delete(List *l, int position) {
    if (l == NULL || empty(l)) {
        printf("Lista vazia. Delete não permitido!\n");
        return '\0';
    }

    if (position > l->size || position <= 0) {
        printf("Posição inválida!\n");
        return '\0';
    }

    Element* element_to_delete = NULL;
    char character = '\0';

    if (position == 1) { 
        element_to_delete = l->head;
        character = element_to_delete->value;
        l->head = l->head->next;
        if (l->head != NULL) {
            l->head->previous = NULL;
        }
    } else {
        Element* previous = NULL;
        element_to_delete = l->head;
        
        for (int i = 1; i < position; i++) {
            previous = element_to_delete;
            element_to_delete = element_to_delete->next;
        }

        if (element_to_delete == NULL) return '\0';

        character = element_to_delete->value;
        
        previous->next = element_to_delete->next;

        if (element_to_delete->next != NULL) {
            element_to_delete->next->previous = previous;
        }
    }

    free(element_to_delete);
    l->size--;
    return character;
}


int main() {

    List *l = start();

    if (l == NULL) {
        return EXIT_FAILURE;
    }

    
    printf("--- 1. Adicionar Elementos ---\n");
    add(l, 'E');
    add(l, 'D'); 
    add(l, 'C'); 
    add(l, 'B'); 
    add(l, 'A');     
    print(l);
    printf("Tamanho atual: %d\n\n", size(l));

    
    printf("--- 2. Modificar Elemento (Posição 3 para 'X') ---\n");
    set(l, 3, 'X'); 
    print(l);
    printf("Elemento na posição 3 (get): %c\n\n", get(l, 3));
    
    printf("--- 3. Excluir Elemento na Posição 1 ('A') ---\n");
    char deleted_char_1 = delete(l, 1);
    printf("Elemento excluído: %c\n", deleted_char_1);
    print(l);
    printf("Tamanho atual: %d\n\n", size(l));

    printf("--- 4. Excluir Elemento na Posição 3 ('D') ---\n");
    char deleted_char_2 = delete(l, 3);
    printf("Elemento excluído: %c\n", deleted_char_2);
    print(l);
    printf("Tamanho atual: %d\n\n", size(l));

    printf("--- 5. Excluir Elemento na Posição 3 ('E', que era o último)\n");
    char deleted_char_3 = delete(l, 3);
    printf("Elemento excluído: %c\n", deleted_char_3);
    print(l);
    printf("Tamanho atual: %d\n\n", size(l));

    printf("--- 6. Esvaziar e Testar Lista Vazia ---\n");
    delete(l, 1);
    delete(l, 1);
    printf("Lista está vazia? %s\n", empty(l) ? "Sim" : "Não");
    print(l);

    destroy(l);
    l = NULL;

    return 0;
}