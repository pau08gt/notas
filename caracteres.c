#include <stdio.h>
#include <locale.h>
#include <windows.h>

int main(void) {
    SetConsoleOutputCP(CP_UTF8); // Salida en UTF-8
    SetConsoleCP(CP_UTF8);       // Entrada (scanf/fgets) en UTF-8
    setlocale(LC_CTYPE, "es_EC.UTF-8");

    printf("Tildes y eñes funcionando en Windows: á é í ó ú ñ\n");
    getchar();
    return 0;
}