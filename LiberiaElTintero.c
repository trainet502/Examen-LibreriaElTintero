#include <stdio.h>
#include "librería.h"

int codigos[50]={1001,1002,1003,1004,1005};
char titulos[50][100]={"Cien anios de soledad","Huasipungo","El principito","Rayuela","Pedro Paramo"};
char autores[50][100]={"Garcia Marquez","Icaza","Saint-Exupery","Cortazar","Rulfo"};
float precios[50]={18.50,12,9.75,21,11.25};
int stock[50]={6,2,10,4,1};
int vendidos[50]={0}, cantidadLibros=5;

float totalRecaudado = 0;
int numVentas = 0;

void cargarLibros(){}

int buscarLibro(int c){
    for(int i=0;i<cantidadLibros;i++)
        if(codigos[i]==c) return i;
    return -1;
}

void mostrarInventario(){
    for(int i=0;i<cantidadLibros;i++)
        printf("%d %s %.2f %d\n",codigos[i],titulos[i],precios[i],stock[i]);
}

void stockBajo(){
    for(int i=0;i<cantidadLibros;i++)
        if(stock[i]<=2)
            printf("%s %d\n",titulos[i],stock[i]);
}

void consultarLibro(){
    int c,i;
    scanf("%d",&c);
    i=buscarLibro(c);
    if(i>=0)
        printf("%s %s %.2f %d\n",titulos[i],autores[i],precios[i],stock[i]);
    else printf("No existe\n");
}

void reponerStock(){
    int c,n,i;
    scanf("%d%d",&c,&n);
    i=buscarLibro(c);
    if(i>=0 && n>0) stock[i]+=n;
    else printf("Error\n");
}

void registrarLibro(){
    int i=cantidadLibros, c, s;
    float p;

    if(i>=50) return;

    printf("Codigo, precio y stock: ");
    scanf("%d%f%d",&c,&p,&s);

    if(c<1000 || c>9999 || buscarLibro(c)!=-1 || p<=0 || s<0){
        printf("Error\n");
        return;
    }

    printf("Titulo: ");
    scanf(" %99[^\n]",titulos[i]);
    printf("Autor: ");
    scanf(" %99[^\n]",autores[i]);

    codigos[i]=c;
    precios[i]=p;
    stock[i]=s;
    vendidos[i]=0;
    cantidadLibros++;
}

void venderLibro(){
    int cod, cant, i;
    float sub, desc, tot;

    printf("Codigo del libro: ");
    scanf("%d",&cod);

    i=buscarLibro(cod);

    if(i == -1){
        printf("Libro no encontrado\n");
        return;
    }

    printf("Cuantos quiere: ");
    scanf("%d",&cant);

    if(cant <= 0){
        printf("Cantidad invalida\n");
        return;
    }

    if(cant > stock[i]){
        printf("No alcanza, solo quedan %d\n", stock[i]);
        return;
    }

    sub = precios[i] * cant;
    desc = 0;

    if(cant >= 3){
        desc = sub * 0.10;
    }

    tot = sub - desc;

    printf("Sin descuento: %.2f\n", sub);
    printf("Descuento: %.2f\n", desc);
    printf("Total: %.2f\n", tot);

    stock[i] = stock[i] - cant;
    vendidos[i] = vendidos[i] + cant;
    totalRecaudado = totalRecaudado + tot;
    numVentas++;
}

void cierreCaja(){
    int i, mayor = 0, totalVend = 0;

    for(i = 0; i < cantidadLibros; i++){
        totalVend = totalVend + vendidos[i];
    }

    printf("\n--- CIERRE DE CAJA ---\n");
    printf("Total del dia: %.2f\n", totalRecaudado);
    printf("Ventas hechas: %d\n", numVentas);
    printf("Libros vendidos: %d\n", totalVend);

    for(i = 1; i < cantidadLibros; i++){
        if(vendidos[i] > vendidos[mayor]){
            mayor = i;
        }
    }

    if(vendidos[mayor] == 0){
        printf("Hoy no se vendio nada\n");
    } else {
        printf("Mas vendido: %s (%d)\n", titulos[mayor], vendidos[mayor]);
    }
}