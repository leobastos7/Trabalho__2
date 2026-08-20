#include <stdio.h>
#include <time.h>

// Função para obter a data e hora atuais
void data_hora_atual(int *current_day, int *current_month, int *current_year, int *hora, int *min, int *seg) {
    time_t t = time(NULL);
    struct tm lt = *localtime(&t);
    *current_year = lt.tm_year + 1900;
    *current_month = lt.tm_mon + 1;
    *current_day = lt.tm_mday;
    *hora = lt.tm_hour;
    *min = lt.tm_min;
    *seg = lt.tm_sec;
}

// Função para validar a data
int data_valida(int dia, int mes, int ano) {
    if (ano < 1900 || ano > 2100) return 0; // Ano fora do intervalo permitido
    if (mes < 1 || mes > 12) return 0; // Mês inválido

    // Dias por mês (considerando fevereiro com ano bissexto)
    int dias_no_mes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0)) {
        dias_no_mes[1] = 29; // Ano bissexto
    }

    if (dia < 1 || dia > dias_no_mes[mes - 1]) return 0; // Dia inválido

    return 1;
}

int main() {
    //Nasc = nascimento (seria o aniversário do usuário)
    char nasc[100];
    int dia_nasc, mes_nasc, ano_nasc;
    int dia_atual, mes_atual, ano_atual;
    int hora, min, seg;

    // Solicita a data de nascimento no formato DDMMAAAA
    printf("Digite sua data de nascimento (DDMMAAAA): ");
    scanf("%s", nasc);

    // Lê os valores de dia, mês e ano do formato DDMMAAAA
    if (sscanf(nasc, "%2d%2d%4d", &dia_nasc, &mes_nasc, &ano_nasc) != 3) {
        printf("Formato de data inválido! Use DDMMAAAA.\n");
        return 1;
    }

    // Valida a data de nascimento
    if (!data_valida(dia_nasc, mes_nasc, ano_nasc)) {
        printf("Data de nascimento inválida!\n");
        return 1;
    }

    // Obtém a data atual
    data_hora_atual(&dia_atual, &mes_atual, &ano_atual, &hora, &min, &seg);

    // Verifica se o paciente tem 13 anos ou mais
    int idade = ano_atual - ano_nasc;
    if (idade < 13 || (idade == 13 && (mes_nasc > mes_atual || 
        (mes_nasc == mes_atual && dia_nasc > dia_atual)))) {
        printf("Data Inválida! Paciente deve ter 13 anos ou mais.\n");
    } else {
        printf("Data válida! Paciente tem 13 anos ou mais.\n");
    }

    return 0;
}
