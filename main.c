#include <stdio.h>

#include "tokens.h"
#include "lex.yy.c"
#include "y.tab.c"

int main() {
    // Входная строка для разбора
    const char* input = "int main() { return 0; }";

    // Устанавливаем входную строку для лексера
    yy_scan_string(input);

    // Запускаем парсер
    yyparse();

    // Выводим результат разбора
    printf("Parsing complete!\n");

    // Освобождаем ресурсы, занятые лексером
    yy_delete_buffer(YY_CURRENT_BUFFER);

    return 0;
}
