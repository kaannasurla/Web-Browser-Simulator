/* NASURLA Kaan - 315CC */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// structura unei pagini (exact ca in instructiuni)
struct page {
    int id; // numar intreg
    char url[50]; // sir de maxim 50 caractere
    char *description; // sir de caractere cu dimensiune variabila
};

// structura unui tab (exact ca in instructiuni)
struct tab {
    int id; // numar intreg
    struct page *currentPage; // pagina curenta
    struct stack *backwardStack; // stiva backward
    struct stack *forwardStack; // stiva forward
};

// structura unui nod din stiva
typedef struct stackNode {
    struct page *page; // pointer catre page
    struct stackNode *next; // pointer catre urmatorul nod din stiva
} stackNode;

// structura unei stivei
typedef struct stack {
    stackNode *top; // pointer catre inceputul stivei
    int size; //dimensiunea stivei
} stack;

// structura unui nod de liste de taburi 
typedef struct tabListNode {
    struct tab *tab; // pointer catre tab
    struct tabListNode *next; // pointer catre tabul urmator
    struct tabListNode *prev; // pointer catre tabul precedent
} tabListNode; // lista dublu inlantuita 

// structura unei liste de taburi 
typedef struct tabList {
    tabListNode *head;  // nod santinela
    int count; // numarul de taburi
} tabList; // lista circulara dublu inlantuita cu santinela

// structura unui browser (exact ca in instructiuni)
struct browser {
    struct tab *current; // tabul curent
    struct tabList list; // lista de taburi
};

// initializare stiva noua goala
stack* initStack() {
    stack *s = (stack*)malloc(sizeof(stack)); // alocare memorie stiva
    if (s) {
        s->top = NULL; // initial stiva e goala
        s->size = 0; // dimensiunea e 0
    }
    return s; // returneaza pointer la stiva
}

// adauga pagina stivei
void push(stack *s, struct page *p) {
    if (!s || !p) return;
    stackNode *new_node = (stackNode*)malloc(sizeof(stackNode)); // aloc nod nou
    if (!new_node) return;
    new_node->page = p; // setare pagina
    new_node->next = s->top; // noul nod pointeaza spre fostul varf
    s->top = new_node; // actualizare varf stiva
    s->size++; // cresc dimensiunea
}

// elimina pagina stivei
struct page* pop(stack *s) {
    if (!s || !s->top) return NULL;
    stackNode *old_top = s->top; // retine fostul varf
    struct page *result = old_top->page; // extrag pagina
    s->top = old_top->next; // varful devine urmatorul nod
    free(old_top);
    s->size--; // scad dimensiunea
    return result; // returnez pagina
}

// golesc complet stiva
void freeStack(stack *s) {
    if (!s) return;
    while (pop(s));
} 

// initializare lista taburi
void initTabList(tabList *tl) {
    tl->head = (tabListNode*)malloc(sizeof(tabListNode));
    if (tl->head) {
        tl->head->next = tl->head->prev = tl->head; // lista circulara
        tl->count = 0;
    }
}

// adauga un tab nou la o lista dublu inlantuita circulara
void add(tabList *tl, struct tab *new_tab) {
    if (tl == NULL || new_tab == NULL || tl->head == NULL) {
        return;
    }
    tabListNode *node = malloc(sizeof(tabListNode));
    if (node == NULL) {
        return; // alocare eșuată
    }
    // initializare nod
    node->tab = new_tab;
    node->next = NULL;
    node->prev = NULL;
    // adaug nodul la sfarsitul listei circulare
    tabListNode *last = tl->head->prev;
    // adaug  noul nod în listă
    if (last != NULL) {
        last->next = node;
    }
    node->prev = last;
    node->next = tl->head;
    tl->head->prev = node;
    tl->count = tl->count + 1; // actualizez numarul de taburi
}

// elimina un nod din lista de taburi
void eliminare(tabList *tl, tabListNode *node) {
    if (tl == NULL || node == NULL) {
        return;
    }
    if (tl->head == NULL) {
        return;
    }
    if (node == tl->head) {
        return;
    }
    tabListNode *before = node->prev;
    tabListNode *after = node->next;
    if (before != NULL) {
        before->next = after;
    }
    if (after != NULL) {
        after->prev = before;
    }
    if (node != NULL) {
        free(node);
    }
    if (tl->count > 0) {
        tl->count = tl->count - 1;
    }
}

// creeare browser si initializare
struct browser* initBrowser(struct page *start_page) {
    if (!start_page) return NULL;
    struct browser *br = (struct browser*)malloc(sizeof(struct browser));
    if (!br) return NULL;
    initTabList(&br->list); // initializare lista taburi
    if (!br->list.head) {
        free(br);
        return NULL;
    }
    struct tab *first_tab = (struct tab*)malloc(sizeof(struct tab)); // creez tab
    if (!first_tab) {
        free(br->list.head);
        free(br);
        return NULL;
    }
    first_tab->id = 0; // primul tab are ID 0
    first_tab->currentPage = start_page; // prima pagina
    first_tab->backwardStack = initStack(); // stiva succesoare
    first_tab->forwardStack = initStack(); // stiva predecesoare
    if (!first_tab->backwardStack || !first_tab->forwardStack) {
        if (first_tab->backwardStack) free(first_tab->backwardStack);
        if (first_tab->forwardStack) free(first_tab->forwardStack);
        free(first_tab);
        free(br->list.head);
        free(br);
        return NULL;
    }
    add(&br->list, first_tab); // adaug tabul in lista
    br->current = first_tab;
    return br; // returnare browser
}

// 2.1 Functia NEW_TAB
void newTab(struct browser *br, struct page *default_page, int *next_id_ptr) {
    if (br->list.count > 0) (*next_id_ptr)++;
    struct tab *new_tab = (struct tab*)malloc(sizeof(struct tab)); // aloc pt tab 
    if (!new_tab) return;
    new_tab->id = *next_id_ptr; // setare ID tab
    new_tab->currentPage = default_page; // pagina curenta cea primita ca argument
    new_tab->backwardStack = initStack(); // initializare stiva pentru backward
    new_tab->forwardStack = initStack(); // initializare stiva pentru forward
    if (!new_tab->backwardStack || !new_tab->forwardStack) {
        if (new_tab->backwardStack) free(new_tab->backwardStack);
        if (new_tab->forwardStack) free(new_tab->forwardStack);
        free(new_tab);
        return;
    }
    add(&br->list, new_tab); // adaug noul tab in lista de taburi
    br->current = new_tab;
}

// 2.2 Functia CLOSE
void closeTab(struct browser *b, FILE *out) {
    if (b == NULL || out == NULL) {
        return;
    }
    if (b->current == NULL || b->current->id == 0) {
        fprintf(out, "403 Forbidden\n");
        return;
    }
    tabListNode *pas = b->list.head;
    if (pas == NULL) {
        return;
    }
    pas = pas->next; // incape cautarea (pasul iteratiei)
    // Căutăm nodul corespunzător tab-ului curent
    while (pas != b->list.head) { // caut tabul in lista
        if (pas->tab == b->current) {
            break; // gasit
        }
        pas = pas->next; // avansam la urmatorul nod
    }
    if (pas == b->list.head || pas == NULL) {
        return; // nu am gasit tabul
    }
    // Determinăm noul tab curent
    struct tab *newCurrentTab = NULL;
    if (pas->prev != NULL && pas->prev != b->list.head) {
        newCurrentTab = pas->prev->tab;
    } else if (pas->next != NULL && pas->next != b->list.head) {
        newCurrentTab = pas->next->tab;
    } else {
        newCurrentTab = NULL;
    }
    b->current = newCurrentTab; // actualizare tab curent
    // eliberare memorie ocupata de tabul inchis
    if (pas->tab != NULL) {
        if (pas->tab->backwardStack != NULL) {
            freeStack(pas->tab->backwardStack);
            free(pas->tab->backwardStack);
        }
        if (pas->tab->forwardStack != NULL) {
            freeStack(pas->tab->forwardStack);
            free(pas->tab->forwardStack);
        }
        free(pas->tab);
    }
    eliminare(&b->list, pas);
}

// 2.3 Functia OPEN <ID>
void openTab(struct browser *b, int id, FILE *out) {
    if (b == NULL || b->list.head == NULL) {
        if (out != NULL) {
            fprintf(out, "403 Forbidden\n");
        }
        return;
    }
    tabListNode *start = b->list.head; // cautarea incepe de la capatul listei
    tabListNode *searchNode = start->next; // incep cu primul nod
    int gasit = 0;
    while (searchNode != NULL && searchNode != start) {
        if (searchNode->tab != NULL && searchNode->tab->id == id) {
            gasit = 1;
            break; // daga gasesc tabul ies din bucla
        }
        searchNode = searchNode->next; // avansam la urmatorul nod
    }
    if (gasit) {
        b->current = searchNode->tab; // tabul gasit este cel curent
    } else {
        if (out != NULL) {
            fprintf(out, "403 Forbidden\n");
        }
    }
}

// functie auxiliara pentru 2.4 si 2.5
void switchTab(struct browser *br, int direction) {
    if (!br->current) return;
    tabListNode *current_node = br->list.head->next; // setez primul nod din lista
    while (current_node != br->list.head && current_node->tab != br->current) {
        current_node = current_node->next; // merg la urmatorul nod
    } // caut tabul curent
    if (current_node == br->list.head) return; // daca nu gasesc, iesim
    tabListNode *target_node = NULL;
    if (direction > 0) {
        target_node = current_node->next;
    } else {
        target_node = current_node->prev;
    }
    if (target_node == br->list.head) { // ajuns la capat merg in cealalta directie
        if (direction > 0) {
            target_node = target_node->next;
        } else {
            target_node = target_node->prev;
        }        
    } // determin nodul in functie de directie
    br->current = target_node->tab; // targetul e tabul curent
}

// 2.4 Functia NEXT
void nextTab(struct browser *b) {
    switchTab(b, 1); // pt tabul succesor navighez in fata cu 1
}

// 2.5 Functia PREV
void prevTab(struct browser *b) {
    switchTab(b, -1); // pt tabul precedent navighez in spate cu 1
}

// 2.6 Functia PAGE <ID>
void goToPage(struct browser *br, struct page *new_page, FILE *output) {
    if (!new_page) {
        if (output) fprintf(output, "403 Forbidden\n");
        return;
    }
    if (br->current && br->current->currentPage) { // adaug pagina în stiva back
        push(br->current->backwardStack, br->current->currentPage);
    }
    if (br->current) {
        br->current->currentPage = new_page; // setez noua pagina ca fiind curenta
        freeStack(br->current->forwardStack);
    }
}

// 2.7 Functia BACKWARD
void goBackward(struct browser *br, FILE *output) {
    if (br->current && br->current->backwardStack->size > 0) {
        // salvez pagina curenta pentru a o adauga pe forwardStack
        void *savedPage = br->current->currentPage;
        // scoat ultima pagina din backwardStack si o setez ca pagina curenta
        br->current->currentPage = pop(br->current->backwardStack);
        if (savedPage != NULL) {
            push(br->current->forwardStack, savedPage);
        } // daca aveam o pagina curenta anterioara, o mut in forwardStack
    } else {
        if (output) {
            fprintf(output, "403 Forbidden\n");
        }
    }    
}

// 2.8 Functia FORWARD
void goForward(struct browser *br, FILE *output) {
    if (br->current && br->current->forwardStack->size > 0) {
        // salvez pagina curenta pentru a o adauga pe backwardStack
        void *oldPage = br->current->currentPage;
        // scoat ultima pagina din forwardStack si o setez ca pagina curenta
        br->current->currentPage = pop(br->current->forwardStack);
        if (oldPage != NULL) {
            push(br->current->backwardStack, oldPage);
        } // daca aveam o pagina curenta anterioara, o mut in backwardStack
    } else {
        if (output) {
            fprintf(output, "403 Forbidden\n");
        }
    }
}

// 2.9 Functia PRINT
void print(struct browser *b, FILE *out) {
    if (b == NULL || out == NULL) {
        return;
    }
    if (b->list.head == NULL || b->current == NULL) {
        return;
    }
    tabListNode *pas = b->list.head->next; // incep de la primul tab
    tabListNode *first = NULL;
    while (pas != b->list.head) { // cautam pozitia tabului curent in lista
        if (pas->tab == b->current) {
            first = pas;
            break;
        }
        pas = pas->next;
    }
    if (first == NULL) {
        return;
    }
    tabListNode *p = first;
    int ok = 0;
    while (1) {
        if (p == NULL || p == b->list.head) {
            p = p->next; // daca ajung la capat continui
            continue;
        }
        fprintf(out, "%d ", p->tab->id); // afisez ID
        p = p->next;
        if (p == b->list.head) {
            p = p->next;
        }
        if (p == first) {
            ok = 1; // daca am ajuns inapoi la tabul curent, opresc
        }
        if (ok) {
            break;
        }
    }
    fprintf(out, "\n");
    if (b->current != NULL && b->current->currentPage != NULL) {
        if (b->current->currentPage->description != NULL) {
            fprintf(out, "%s\n", b->current->currentPage->description);
        } // afisare descrierea paginii curente
    }
}

// 2.10 Functia PRINT_HISTORY <ID>
void printHistory(struct browser *b, int tabId, FILE *out) {
    tabListNode *node = b->list.head->next; // pornim de la primul tab
    while (node != b->list.head) { // parcurgem lista circulara
        if (node->tab->id == tabId) {  // am găsit tab-ul căutat
            if (node->tab->forwardStack && node->tab->forwardStack->size > 0) {
            // acces forwardStack invers, fara a copia
                stackNode *current = node->tab->forwardStack->top;
                while (current) { // parcurg stiva forwardStack
                    fprintf(out, "%s\n", current->page->url);
                    current = current->next;
                }
            }
            if (node->tab->currentPage) {
                fprintf(out, "%s\n", node->tab->currentPage->url);
            }
            if (node->tab->backwardStack) { // afisez istoricul backward
                stackNode *hist_node = node->tab->backwardStack->top;
                while (hist_node) { // parcurg stiva backwardStack
                    fprintf(out, "%s\n", hist_node->page->url);
                    hist_node = hist_node->next;
                }
            }
            return;
        }
        node = node->next; // trecem la urmatorul tab
    }
    fprintf(out, "403 Forbidden\n");
}

int main() {
    FILE *fin = fopen("tema1.in", "r"); // deschid fisierul pentru citire
    FILE *fout = fopen("tema1.out", "w"); // deschid fisierul pentru scriere
    struct page implicitPage; // initializare pagina implicita
    implicitPage.id = 0; // conf instructiuni
    strcpy(implicitPage.url, "https://acs.pub.ro/"); // conf instructiuni
    implicitPage.description = strdup("Computer Science"); // conf instructiuni
    int pages = 0;
    fscanf(fin, "%d", &pages); // citire numar pagini
    struct page *allPages = (struct page*)malloc(sizeof(struct page) * pages);
    for (int i = 0; i < pages; i++) {
        fscanf(fin, "%d %49s", &allPages[i].id, allPages[i].url); // citire id url
        fgetc(fin); // Skip newline
        char descBuffer[1000];
        if (fgets(descBuffer, sizeof(descBuffer), fin) != NULL) {
            descBuffer[strcspn(descBuffer, "\n")] = '\0';
            allPages[i].description = strdup(descBuffer);
        } else {  // citesc descrierea
            allPages[i].description = strdup("");
        }
    }
    struct browser *nav = initBrowser(&implicitPage);
    int next_tab_id = 0;
    int operatie = 0;
    fscanf(fin, "%d", &operatie);
    while (operatie > 0) {
        char command[32] = {0};
        fscanf(fin, "%31s", command); // citesc comanda
        
        if (strcmp(command, "NEW_TAB") == 0) {
            newTab(nav, &implicitPage, &next_tab_id);
        } 
        else if (strcmp(command, "CLOSE") == 0) {
            closeTab(nav, fout);
        } 
        else if (strcmp(command, "OPEN") == 0) {
            int openId = -1;
            fscanf(fin, "%d", &openId);
            openTab(nav, openId, fout);
        } 
        else if (strcmp(command, "NEXT") == 0) {
            nextTab(nav);
        } 
        else if (strcmp(command, "PREV") == 0) {
            prevTab(nav);
        } 
        else if (strcmp(command, "PAGE") == 0) {
            int id = 0;
            fscanf(fin, "%d", &id);
            struct page *pageFound = NULL;
            for (int k = 0; k < pages; k++) {
                if (allPages[k].id == id) {
                    pageFound = &allPages[k];
                    break;
                }
            }
            goToPage(nav, pageFound, fout);
        } 
        else if (strcmp(command, "BACKWARD") == 0) {
            goBackward(nav, fout);
        } 
        else if (strcmp(command, "FORWARD") == 0) {
            goForward(nav, fout);
        } 
        else if (strcmp(command, "PRINT") == 0) {
            print(nav, fout);
        } 
        else if (strcmp(command, "PRINT_HISTORY") == 0) {
            int historyId;
            fscanf(fin, "%d", &historyId);
            printHistory(nav, historyId, fout);
        }
        operatie--;
    }
    if (allPages != NULL) { // eliberez memoria alocata pentru pagini
        for (int p = 0; p < pages; p++) {
            if (allPages[p].description) {
                free(allPages[p].description);
            }
        }
        free(allPages);
    }
    if (nav != NULL) { // sterg spatiul pentru browser si taburi
        if (nav->list.head != NULL) {
            tabListNode *pas = nav->list.head->next;
            while (pas != nav->list.head) {
                tabListNode *toFree = pas;
                pas = pas->next;
                if (toFree->tab != NULL) {
                    freeStack(toFree->tab->backwardStack);
                    freeStack(toFree->tab->forwardStack);
                    free(toFree->tab->backwardStack);
                    free(toFree->tab->forwardStack);
                    free(toFree->tab);
                }
                free(toFree);
            }
            free(nav->list.head);
        }
        free(nav);
    }
    if (implicitPage.description != NULL) {
        free(implicitPage.description);
    }
    fclose(fin);
    fclose(fout);
    return 0;
}