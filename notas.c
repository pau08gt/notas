#include <stdio.h>

/*
Ingrese 3 notas entre 1 y 10, y luego calcular si el estudiante
aprobo y no aprobo la asignatura

*/
void main(){
    float nota1,nota2,nota3,promedio;
    promedio=0.0;
    int cont=1;

    do{
        printf("Ingrese la nota %d: ",cont);
        scanf("%f",&nota1);
        if(nota1<1.0 || nota1>10 ){
            printf("Error! dato fuera de rango\n");
        }
    } while(nota1<1.0 || nota1>10 );   
    cont++;
    do{
        printf("Ingrese la nota %d: ",cont);
        scanf("%f",&nota2);
        if(nota2<1.0 || nota2>10 ){
            printf("Error! dato fuera de rango\n");
        }
    } while(nota2<1.0 || nota2>10 );   
    cont++;
    do{
        printf("Ingrese la nota %d: ",cont);
        scanf("%f",&nota3);
        if(nota3<1.0 || nota3>10 ){
            printf("Error! dato fuera de rango\n");
        }
    } while(nota3<1.0 || nota3>10 );   

    promedio=nota1*0.25+nota2*0.35+nota3*0.4;

    if(promedio>=6.0){
        printf("\nAprobo la materia con %.2f",promedio);
    }else{
        printf("\nNo aprobo la materia obtuvo: %.2f",promedio);
    }
}
