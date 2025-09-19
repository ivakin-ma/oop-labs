#include"func.h"
#include"readline/readline.h"
#include<stdlib.h>
int main() {
    char *name = readline("Введите имя: ");
    if (name==nullptr) {
        return 1;
    }
    char *number = nullptr;
    if (is_nummer(&number)==1) {
        free(name);
        return 1;
    }
    time_t t;
    printf("Введите время последнего звонка: ");
    scanf("%lu", &t); // NOLINT(*-err34-c)
    Abonent a = create(name, number, t);
    char *s = func(a);
    printf("%s", s);
    free(s);
    free(name);
    free(number);
    free(a.name);
    free(a.number);
    return 1;
}