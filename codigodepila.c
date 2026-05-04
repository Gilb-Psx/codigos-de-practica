#include  <stdio.h>
#include  <stlib.h>

struct Dato{
    int d;
    struct Dato *Ptrsig;
};

int menu(void){
    int op;
    printf("--MENU--");
    printf("1. Crear dato ");
    printf("2. Funciones");
    printf("3. Mostrar datos");
    printf("4. Eliminar ultimo dato");
    printf("5. Salir y borrar");
    scanf("%d", &op);
    return op;
};

int subMenu(void){
    int sub;
    printf("--SUB MENU--");
    printf("1. Buscar");
    printf("2. Contar");
    printf("3. Reempazar");
    printf("4. Salida");
    scanf("%d", &sub);
    return sub;
};

struct Dato* crearDato(){
    struct Dato *nuevo=(struct Dato*)malloc(sizeof(struct Dato));
    if(nuevo==NULL){
        return NULL;
    }else{
        printf("Ingrese un valor entero ._.: ");
        scanf("%d", &nuevo->d);
        nuevo->Ptrsig=NULL;
        return nuevo;
    }
}


void buscar(struct Dato *Ptr){
    int x, encontrado = 0;
    struct Dato *aux = Ptr;

    printf("Numero a buscar: ");
    scanf("%d", &x);

    while(aux != NULL){
        if(aux->d == x){
            encontrado = 1;
            break;
        }
        aux = aux->Ptrsig;
    }

    if(encontrado)
        printf("Encontrado\n");
    else
        printf("No encontrado\n");
}

void contar(struct Dato *Ptr){
    int c = 0;
    struct Dato *aux = Ptr;

    while(aux != NULL){
        c++;
        aux = aux->Ptrsig;
    }

    printf("Total: %d\n", c);
}

void reemplazar(struct Dato *Ptr){
    int viejo, nuevo;
    struct Dato *aux = Ptr;

    printf("Valor a reemplazar: ");
    scanf("%d", &viejo);
    printf("Nuevo valor: ");
    scanf("%d", &nuevo);

    while(aux != NULL){
        if(aux->d == viejo){
            aux->d = nuevo;
        }
        aux = aux->Ptrsig;
    }
}

int main(void){
    int op, sub;
    struct Dato *Ptr=NULL;
    struct Dato *nuevo, *Ptraux, *ant;

    do{
        op = menu();
        switch(op){
            case 1:
                nuevo = crearDato();
                if(nuevo==NULL){
                    printf("No se reservo memoria")
                }else{
                    if(Ptr==NULL){
                        Ptr = nuevo;
                    }else{
                        Ptraux = Ptr;
                        while (Ptraux->Ptrsig!=NULL){
                            Ptraux = Ptraux->Ptrsig;
                        }
                        Ptraux->Ptrsig = nuevo;
                    }
                }
                break;

            case 2:
                do{
                 sub =subMenu(),
                    switch(sub) {
                    case 1:
                        buscar(Ptr);
                    break;
                    case 2:
                        contar(Ptr);
                    break;
                    case 3:
                        reemplazar(Ptr);
                    break;

                     }
                }while(sub != 5);

            break;

            case 3:
                if(Ptr != NULL){
                    Ptraux = Ptr;
                    while(Ptraux != NULL){
                        printf("%d ->", Ptraux->d);
                        Ptraux = Ptraux->Ptrsig;
                    }
                    printf("NULL");
                }else{
                    printf("No hay datos");
                }
            break;
            
            case 4:
                if(Ptr == NULL){
                    printf("Lsta sin datos");
                }else if(Ptr->Ptrsig == NULL){
                    free(Ptr);
                    Ptr = NULL;
                }else{
                    Ptraux = Ptr;
                    while(Ptraux->Ptrsig != NULL){
                        ant = Ptraux;
                        Ptraux = Ptraux->Ptrsig;
                    }
                    ant->Ptrsig = NULL;
                    free(Ptraux);
                }
            break;

            case 5:
                while(Ptr!=NULL){
                    Ptraux = Ptr;
                    Ptr = Ptr->Ptrsig;
                    free(Ptraux);
                }
                printf("saliendo :)");
            break;

            default:
                printf("opcion invalida");

        }
    }while(op != 5);

    return 0;
}