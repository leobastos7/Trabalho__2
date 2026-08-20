#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <time.h>
#include <stdlib.h>

#define MAX_PACIENTES 50
#define MAX_CONSULTAS 100
typedef struct
{
    char cpf[12];
    char nome[51];
    char data_de_nascimento[9];
}Paciente;

Paciente pacientes[MAX_PACIENTES];



//Struct para os agendamentos
typedef struct {
    char cpf[12];
    char data_consulta[9]; // Formato DDMMAAAA
    char hora_inicio[6];   // Formato HHMM
    char hora_fim[6];   // Formato HHMM
    char status;
} Consulta;
 
 



//FUNÇÃO DE LAYOUT DO MENU PRINCIPAL
int menu_principal() {
    int op;
    char c; // Para capturar caracteres inválidos

    do {
        printf("\nMenu principal\n");
        printf("1-Cadastro de pacientes\n");
        printf("2-Agenda\n");
        printf("3-Fim\n");
        printf("Escolha uma opcao (1-3):\n");

        // Verifica se o scanf leu um número inteiro válido
        if (scanf("%d", &op) != 1) {
            printf("Entrada invalida! Apenas numeros entre 1 e 3 são aceitos.\n");

            // Limpa o buffer de entrada
            while ((c = getchar()) != '\n' && c != EOF);

            op = -1; // Força a repetição do loop
        } else if (op < 1 || op > 3) {
            printf("Opcao fora do intervalo. Digite um numero entre 1 e 3.\n");
        }
    } while (op < 1 || op > 3);

    return op;
}



//FUNÇÃO DE LAYOUT DO CADASTRO DE PACIENTES
int cadastro_pacientes(){
    int op;
    char c; // Para capturar caracteres inválidos

    do {
        printf("\nMenu do Cadastro de Pacientes\n");
        printf("1-Cadastrar novo paciente\n");
        printf("2-Excluir paciente\n");
        printf("3-Listar pacientes (ordenado por CPF)\n");
        printf("4-Listar pacientes (ordenado por nome)\n");
        printf("5-Voltar p/ menu principal\n");
        printf("Escolha uma opcao (1-5):\n");

        // Verifica se o scanf lê um inteiro válido
        if (scanf("%d", &op) != 1) {
            printf("Entrada invalida! Apenas numeros entre 1 e 5 são aceitos.\n");

            // Limpa o buffer de entrada caso tenha lido caracteres inválidos
            while ((c = getchar()) != '\n' && c != EOF);

            op = -1; // Força a repetição do loop
        } else if (op < 1 || op > 5) {
            printf("Opcao fora do intervalo valido. Digite um numero entre 1 e 5.\n");
        }
    } while (op < 1 || op > 5);

    return op;
}



//FUNÇÃO DE LAYOUT DA AGENDA
int agenda(){
    int op;
    char c; // Para capturar caracteres inválidos

    do {
        printf("\nAgenda\n");
        printf("1-Agendar consulta\n");
        printf("2-Cancelar agendamento\n");
        printf("3-Listar agenda\n");
        printf("4-Voltar p/ menu principal\n");
        printf("Escolha uma opcao (1-4):\n");

        // Verifica se o scanf lê um inteiro válido
        if (scanf("%d", &op) != 1) {
            printf("Entrada invalida! Apenas numeros entre 1 e 4 são aceitos.\n");

            // Limpa o buffer de entrada caso tenha lido caracteres inválidos
            while ((c = getchar()) != '\n' && c != EOF);

            op = -1; // Força a repetição do loop
        } else if (op < 1 || op > 4) {
            printf("Opcao fora do intervalo valido. Digite um numero entre 1 e 4.\n");
        }
    } while (op < 1 || op > 4);

    return op;
}



//FUNÇÃO NOME
int nome(Paciente *novo_paciente)
 {
    int c;

    //esse while limpa o buffer antes de inserir o nome
    while ((c = getchar()) != '\n' && c != EOF);

    printf("\nDigite o nome do(a) paciente (maximo de 50 caracteres):\n");
    fgets(novo_paciente->nome, sizeof(novo_paciente->nome), stdin);


    size_t len = strlen(novo_paciente->nome);
    if (len > 0 && novo_paciente->nome[len - 1] == '\n') {
        novo_paciente->nome[len - 1] = '\0';
    }


    while (strlen(novo_paciente->nome) < 4) {
        printf("Entrada invalida. O nome deve ter pelo menos 4 caracteres.\n");
        printf("Digite seu nome novamente (maximo de 50 caracteres):\n");
            fgets(novo_paciente->nome, sizeof(novo_paciente->nome), stdin);

        // Remover novamente o '\n', se existir
        len = strlen(novo_paciente->nome);
        if (len > 0 && novo_paciente->nome[len - 1] == '\n') {
            novo_paciente->nome[len - 1] = '\0';
        }
    }

    //PASSA O NOME PRA CAIXA ALTA
    for (int i = 0; novo_paciente->nome[i] != '\0'; i++) {
        novo_paciente->nome[i] = toupper(novo_paciente->nome[i]);
    }


    printf("Nome cadastrado: %s\n", novo_paciente->nome);
        return 0;
}



// Função para validar o CPF
bool cpf_valido(const char *cpf_str) {
    int cpf[11];

    // Verifica se a entrada tem exatamente 11 caracteres
    if (strlen(cpf_str) != 11) {
        return false;
    }

    // Converte os caracteres para inteiros e valida se são números
    for (int i = 0; i < 11; i++) {
        if (cpf_str[i] < '0' || cpf_str[i] > '9') {
            return false;
        }
        cpf[i] = cpf_str[i] - '0';
    }

    // Verifica se todos os dígitos são iguais
    bool todosIguais = true;
    for (int i = 1; i < 11; i++) {
        if (cpf[i] != cpf[0]) {
            todosIguais = false;
            break;
        }
    }
    if (todosIguais) {
        return false;
    }

    // Calcula o primeiro dígito verificador
    int soma = 0;
    for (int i = 0; i < 9; i++) {
        soma += cpf[i] * (10 - i);
    }
    int resto = soma % 11;
    int digito1 = (resto < 2) ? 0 : 11 - resto;

    // Calcula o segundo dígito verificador
    soma = 0;
    for (int i = 0; i < 10; i++) {
        soma += cpf[i] * (11 - i);
    }
    resto = soma % 11;
    int digito2 = (resto < 2) ? 0 : 11 - resto;

    // Verifica se os dígitos verificadores são válidos
    return digito1 == cpf[9] && digito2 == cpf[10];
}



//CPF
void cpf(Paciente *novo_paciente){
    char cpf[12];

    printf("Digite o numero do CPF sem pontos, espaços ou traços:\n");
    scanf("%11s", novo_paciente->cpf);

    while (!cpf_valido(novo_paciente->cpf)) {
        printf("O cpf digitado não é válido!\n");
        printf("Digite novamente.\nCPF:");
        scanf("%11s", novo_paciente->cpf);
    }

    printf("O CPF digitado é válido!\n");
}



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



//DATA DE NASCIMENTO
void data(Paciente *novo_paciente){
    //Nasc = nascimento (seria o aniversário do usuário)
    char nasc[100];
    int dia, mes, ano;
    int dia_atual, mes_atual, ano_atual;
    int hora, min, seg;


    while(1){
        // Solicita a data de nascimento no formato DDMMAAAA

    printf("Digite sua data de nascimento (DDMMAAAA): ");
    scanf("%s", nasc);
    while (getchar() != '\n');



    if (strlen(nasc) != 8 || sscanf(nasc, "%2d%2d%4d", &dia, &mes, &ano) != 3) {
    printf("Erro: Formato inválido! Use DDMMAAAA.\n");
    continue;
    }


    if (ano < 1900 || ano > 2100){
        printf("Formato de data inválido! Use DDMMAAAA.\n");
        continue;
    }
    if (mes < 1 || mes > 12){
        printf("Mes invalido! Use DDMMAAAA.\n");
        continue;
    }

    // Dias por mês (considerando fevereiro com ano bissexto)
    int dias_no_mes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0)) {
        dias_no_mes[1] = 29; // Ano bissexto
    }

    if (dia < 1 || dia > dias_no_mes[mes - 1]){
        printf("Dia invalido! Use DDMMAAAA.\n");
        continue;
    }

    // Obtém a data atual
    data_hora_atual(&dia_atual, &mes_atual, &ano_atual, &hora, &min, &seg);

    // Verifica se o paciente tem 13 anos ou mais
    int idade = ano_atual - ano;
    if (idade < 13 || (idade == 13 && (mes > mes_atual ||
        (mes == mes_atual && dia > dia_atual)))) {
        printf("Data Invalida! Paciente deve ter 13 anos ou mais.\n");
        continue;
    } else {
        printf("Data válida! Paciente tem 13 anos ou mais.\n");
        snprintf(novo_paciente->data_de_nascimento, sizeof(novo_paciente->data_de_nascimento), "%02d%02d%04d", dia, mes, ano);

            break;
    }
}
}



//LAYOUT DE CADASTRO DE NOVOS PACIENTES
int cadastrar_novos_pacientes(Paciente pacientes[], int *total_pacientes) {
    if (*total_pacientes >= MAX_PACIENTES) {
        printf("Número máximo de pacientes atingido!\n");
        return -1; // Retorna um erro se não houver espaço
    }

    Paciente novo_paciente;
    nome(&novo_paciente);

    // LOOP DE REPETIÇÃO DE CPF COMEÇA AQUI
    while (1) {
        bool cpf_duplicado = false;

        cpf(&novo_paciente); // Solicita o CPF

        // Percorre o array de pacientes para verificar duplicidade
        for (int i = 0; i < *total_pacientes; i++) {
            if (strcmp(pacientes[i].cpf, novo_paciente.cpf) == 0) {
                printf("Erro: O CPF digitado já está cadastrado para outro paciente.\n");
                cpf_duplicado = true; // Marca que há duplicidade
                break; // Sai do loop, não precisa verificar os outros
            }
        }

        if (!cpf_duplicado) {
            break; // Sai do loop principal, CPF é único
        }
    }
    // LOOP DE REPETIÇÃO DE CPF ENCERRA AQUI

    data(&novo_paciente);
    
    // Salvando o Novo paciente
    pacientes[*total_pacientes] = novo_paciente; // Use *total_pacientes para acessar o valor
    (*total_pacientes)++; // Incrementa o total de pacientes
    printf("\nPaciente cadastrado com sucesso!\n");
    printf("Total de pacientes: %d\n", *total_pacientes); // Use *total_pacientes para acessar o valor
    return 0;
}



//EXCLUSÃO DE PACIENTES
void excluir_paciente(Paciente pacientes[], int *total_pacientes) {
    char cpf_remover[12];
    bool encontrado = false;

    // Solicita o CPF do paciente a ser removido
    printf("Digite o CPF do paciente a ser excluído (sem pontos ou traços): ");
    scanf("%11s", cpf_remover);

    // Procura pelo CPF no array de pacientes
    for (int i = 0; i < *total_pacientes; i++) { // Use *total_pacientes
        if (strcmp(pacientes[i].cpf, cpf_remover) == 0) {
            encontrado = true;

            // Desloca os elementos subsequentes para preencher o espaço
            for (int j = i; j < *total_pacientes - 1; j++) {
                pacientes[j] = pacientes[j + 1];
            }

            // Reduz o número total de pacientes
            (*total_pacientes)--; // Decrementa corretamente
            printf("Paciente com CPF %s excluído com sucesso!\n", cpf_remover);
            break;
        }
    }

    if (!encontrado) {
        printf("Nenhum paciente encontrado com o CPF %s.\n", cpf_remover);
    }


    if (!encontrado) {
        printf("Nenhum paciente encontrado com o CPF %s.\n", cpf_remover);
    }
}



//BUBBLESORT DE cpf
void bubble_sort_pacientes(Paciente lista_pacientes[], int num_pacientes) {
    bool trocou = true;

    for (int k = num_pacientes - 1; k > 0 && trocou; k--) {
        trocou = false;

        for (int i = 0; i < k; i++) {
            // Compara os CPFs dos pacientes
            if (strcmp(lista_pacientes[i].cpf, lista_pacientes[i + 1].cpf) > 0) {
                // Troca os pacientes de posição
                Paciente aux = lista_pacientes[i + 1];
                lista_pacientes[i + 1] = lista_pacientes[i];
                lista_pacientes[i] = aux;
                trocou = true;
            }
        }
    }
}



//LISTAGEM POR CPF
void listar_pacientes_ordenados(Paciente pacientes[], int total_pacientes) {
    // Ordena os pacientes por CPF
    bubble_sort_pacientes(pacientes, total_pacientes);

    int dia_atual, mes_atual, ano_atual, hora, min, seg;
    data_hora_atual(&dia_atual, &mes_atual, &ano_atual, &hora, &min, &seg);


    //Linha de cima
    for(int i = 0; i < 60; i++){
        printf("-");
    }
    printf("\n");
    printf("CPF");
    for(int i = 0; i < 9; i++){
        printf(" ");
    }
    printf("Nome");
    for(int i = 0; i < 30; i++){
        printf(" ");
    }
    printf("Dt.Nasc.");
    printf(" ");
    printf("Idade\n");
    //Linha embaixo do cabeçalho
    for(int i = 0; i < 60; i++){
        printf("-");
    }
    printf("\n");

    for (int i = 0; i < total_pacientes; i++) {
    // Formatar a data de nascimento
    char data_formatada[11];
    snprintf(data_formatada, sizeof(data_formatada), "%.2s/%.2s/%.4s",
             pacientes[i].data_de_nascimento,           // Dia
             pacientes[i].data_de_nascimento + 2,       // Mês
             pacientes[i].data_de_nascimento + 4);      // Ano

    // Calcular a idade
    int dia_nasc = atoi(pacientes[i].data_de_nascimento);
    int mes_nasc = atoi(pacientes[i].data_de_nascimento + 2);
    int ano_nasc = atoi(pacientes[i].data_de_nascimento + 4);

    int idade = ano_atual - ano_nasc;
    if (mes_atual < mes_nasc || (mes_atual == mes_nasc && dia_atual < dia_nasc)) {
        idade--; // Ajustar caso o aniversário ainda não tenha ocorrido no ano atual
    }

    // Imprimir os dados no formato desejado
    printf("%s %s", pacientes[i].cpf, pacientes[i].nome);
    int espaco = strlen(pacientes[i].nome);
    for (int k = 0; k < (33 - espaco); k++) {
        printf(" ");
    }
    printf("%s  %d\n", data_formatada, idade);
}

    
    for(int i = 0; i < 60; i++){
        printf("-");
    }

}



void bubble_sort_por_nome(Paciente lista_pacientes[], int num_pacientes) {
    bool trocou = true;

    for (int k = num_pacientes - 1; k > 0 && trocou; k--) {
        trocou = false;

        for (int i = 0; i < k; i++) {
            if (strcmp(lista_pacientes[i].nome, lista_pacientes[i + 1].nome) > 0) {
                Paciente aux = lista_pacientes[i + 1];
                lista_pacientes[i + 1] = lista_pacientes[i];
                lista_pacientes[i] = aux;
                trocou = true;
            }
        }
    }
}



void listar_pacientes_por_nome(Paciente pacientes[], int total_pacientes){

        
        bubble_sort_por_nome(pacientes, total_pacientes);
                 int dia_atual, mes_atual, ano_atual, hora, min, seg;
    data_hora_atual(&dia_atual, &mes_atual, &ano_atual, &hora, &min, &seg);


    //Linha de cima
    for(int i = 0; i < 60; i++){
        printf("-");
    }
    printf("\n");
    printf("CPF");
    for(int i = 0; i < 9; i++){
        printf(" ");
    }
    printf("Nome");
    for(int i = 0; i < 30; i++){
        printf(" ");
    }
    printf("Dt.Nasc.");
    printf(" ");
    printf("Idade\n");
    //Linha embaixo do cabeçalho
    for(int i = 0; i < 60; i++){
        printf("-");
    }
    printf("\n");

    for (int i = 0; i < total_pacientes; i++) {
        // Formatar a data de nascimento
        char data_formatada[11];
        snprintf(data_formatada, sizeof(data_formatada), "%.2s/%.2s/%.4s",
                 pacientes[i].data_de_nascimento,           // Dia
                 pacientes[i].data_de_nascimento + 2,       // Mês
                 pacientes[i].data_de_nascimento + 4);      // Ano

        // Calcular a idade
        int dia_nasc = atoi(pacientes[i].data_de_nascimento);
        int mes_nasc = atoi(pacientes[i].data_de_nascimento + 2);
        int ano_nasc = atoi(pacientes[i].data_de_nascimento + 4);

        int idade = ano_atual - ano_nasc;
        if (mes_atual < mes_nasc || (mes_atual == mes_nasc && dia_atual < dia_nasc)) {
            idade--; // Ajustar caso o aniversário ainda não tenha ocorrido no ano atual
        }

        // Imprimir os dados no formato desejado
        printf("%s %s",
               pacientes[i].cpf,
               pacientes[i].nome);
        int espaco = strlen(pacientes[i].nome);
        for(int k = 0; k < (33 - espaco); k++){
            printf(" ");
        }
        printf("%s  %d\n", data_formatada, idade);
        
        
    }
    
    for(int i = 0; i < 60; i++){
        printf("-");
    }

}



//FUNÇÃO PARA VER SE JA TEM CPF EXISTENTE 
bool cpf_existe(const char *cpf, Paciente pacientes[], int total_pacientes) {
    for (int i = 0; i < total_pacientes; i++) {
        if (strcmp(pacientes[i].cpf, cpf) == 0) {
            return true; // CPF encontrado
        }
    }
    return false; // CPF não encontrado
}



//FUNÇÃO PARA VER SE JA TEM CONSULTA NAQUELA DATA/HORA
bool consulta_existente(Consulta total_consultas[], int num_consultas, char* data_consulta, char* hora_inicio, char* hora_fim) {
    for (int i = 0; i < num_consultas; i++) {
        if (strcmp(total_consultas[i].data_consulta, data_consulta) == 0) {
            if (strcmp(hora_inicio, total_consultas[i].hora_fim) < 0 && strcmp(hora_fim, total_consultas[i].hora_inicio) > 0) {
                return true; // Overlap found
            }
        }
    }
    return false; // No overlap
}



bool verifica_intervalo_15_minutos(char* hora) {
    int horas, minutos;
    
    // Converte a string de hora para horas e minutos
    sscanf(hora, "%2d%2d", &horas, &minutos);
    
    // Verifica se os minutos são múltiplos de 15
    if (minutos % 15 == 0) {
        return true; // Intervalo válido
    } else {
        return false; // Intervalo inválido
    }
}

bool verifica_horario_valido(char* hora) {
    int horas, minutos;
    sscanf(hora, "%2d%2d", &horas, &minutos);
    
    // Verifica se a hora está entre 08:00 e 19:00
    if (horas < 8 || horas > 19 || (horas == 19 && minutos > 0)) {
        return false; // Hora inválida
    }
    return true; // Hora válida
}

void agendar_consulta(Paciente pacientes[], int total_pacientes, Consulta total_consultas[], int *num_consultas) {
    char data_consulta[9];
    char hora_inicio[6];
    char hora_fim[6];
    char cpf[12];

    // Data e hora atuais para debug
    const char data_atual[9] = "07082006"; // 07/08/2006
    const char hora_atual[6] = "0830";      // 08:30

    printf("Digite o CPF do paciente: ");
    scanf("%s", cpf);

    if (!cpf_existe(cpf, pacientes, total_pacientes)) {
        printf("Erro: paciente não cadastrado!\n");
        return;
    }

    // Loop para obter uma data válida
    while (true) {
        printf("Digite a data da consulta (DDMMYYYY): ");
        scanf("%s", data_consulta);

        if (strcmp(data_consulta, data_atual) < 0) {
            printf("Erro: A data da consulta deve ser uma data futura. Tente novamente.\n");
            continue; // Continua o loop se a data for passada
        }
        break; // Sai do loop se a data for válida
    }

    // Loop para obter uma hora inicial válida
    while (true) {
        printf("Digite a hora inicial (HHMM): ");
        scanf("%s", hora_inicio);

        // Verifica se a hora inicial é válida
        if (!verifica_intervalo_15_minutos(hora_inicio) || !verifica_horario_valido(hora_inicio)) {
            printf("Erro: A hora inicial deve ser um múltiplo de 15 minutos e estar entre 08:00 e 21:00. Tente novamente.\n");
            continue; // Continua o loop
        }

        // Se a data for igual à data atual, verifica se a hora inicial é maior que a hora atual
        if (strcmp(data_consulta, data_atual) == 0 && strcmp(hora_inicio, hora_atual) <= 0) {
            printf("Erro: A hora inicial deve ser maior que a hora atual.\n");
            continue; // Continua o loop
        }

        break; // Sai do loop se a hora for válida
    }

    // Loop para obter uma hora final válida
    while (true) {
        printf("Digite a hora final (HHMM): ");
        scanf("%s", hora_fim);

        // Verifica se a hora final é válida
        if (!verifica_intervalo_15_minutos(hora_fim) || !verifica_horario_valido(hora_fim)) {
            printf("Erro: A hora final deve ser um múltiplo de 15 minutos e estar entre 08:00 e 21:00. Tente novamente.\n");
            continue; // Continua o loop
        }

        if (strcmp(hora_fim, hora_inicio) <= 0) {
            printf("Erro: A hora final deve ser maior que a hora inicial.\n");
            continue; // Continua o loop se a hora final não for maior
        }

        break; // Sai do loop se a hora for válida
    }

    bool exists = consulta_existente(total_consultas, *num_consultas, data_consulta, hora_inicio, hora_fim);

    if (exists) {
        printf("CPF: %s\n", cpf);
        printf("Data da consulta: %s\n", data_consulta);
        printf("Hora inicial: %s\n", hora_inicio);
        printf("Hora final: %s\n", hora_fim);
        printf("Erro: Já existe uma consulta agendada nesse período.\n");
    } else {
        // Adiciona a nova consulta ao array de consultas
        strcpy(total_consultas[*num_consultas].cpf, cpf);
        strcpy(total_consultas[*num_consultas].data_consulta, data_consulta);
        strcpy(total_consultas[*num_consultas].hora_inicio, hora_inicio);
        strcpy(total_consultas[*num_consultas].hora_fim, hora_fim);
        (*num_consultas)++; // Incrementa o número de consultas
        printf("Consulta agendada com sucesso!\n");
    }
}

//Função para cancelar a Consulta
void cancelar_consulta(Consulta total_consultas[], int *num_consultas) {
    char cpf[12];
    bool encontrado = false;
    bool ja_realizada = false;

    printf("Digite o CPF do paciente para cancelar a consulta: ");
    scanf("%s", cpf);

    for (int i = 0; i < *num_consultas; i++) {
        if (strcmp(total_consultas[i].cpf, cpf) == 0) {
            encontrado = true;
            // Verifica se a consulta já foi realizada
            if (total_consultas[i].status == 'R') { // Supondo que 'R' indica que a consulta foi realizada
                ja_realizada = true;
                break;
            }
            // Move as consultas para cima para "remover" a consulta cancelada
            for (int j = i; j < *num_consultas - 1; j++) {
                total_consultas[j] = total_consultas[j + 1];
            }
            (*num_consultas)--; // Decrementa o número de consultas
            printf("CPF: %s\n", cpf);
            printf("Consulta cancelada com sucesso!");
            break;
        }
    }

    if (!encontrado) {
         printf("CPF: %s\n", cpf);
        printf("Erro: Nenhuma consulta encontrada para o CPF: %s\n", cpf);
    } else if (ja_realizada) {
         printf("CPF: %s\n", cpf);
        printf("Erro: paciente estava agendado para uma consulta já realizada.\n");
    }
}

int main() {
    int op;
    Paciente pacientes[MAX_PACIENTES];
    int total_pacientes = 0;
    Consulta total_consultas[MAX_CONSULTAS];
    int num_consultas = 0;

    while (1) { // Loop principal
        op = menu_principal();

        // Menu principal
        if (op == 1) {  // Cadastro de pacientes
            while (1) {
                op = cadastro_pacientes();

                if (op == 1) {
                    if (total_pacientes >= MAX_PACIENTES) {
                        printf("Número máximo de pacientes atingido!\n");
                        break;
                    }
                    cadastrar_novos_pacientes(pacientes, &total_pacientes);
                    break;
                }

                if (op == 2) {
                    if (total_pacientes == 0) {
                        printf("\nAinda não há pacientes cadastrados para exclusão.\n");
                        op = 1;
                        break;
                    }
                    excluir_paciente(pacientes, &total_pacientes);
                    op = 1;
                    break;
                }

                if (op == 3) {
                    if (total_pacientes == 0) {
                        printf("\nAinda não há pacientes cadastrados na lista.\n");
                        op = 1;
                        break;
                    }
                    listar_pacientes_ordenados(pacientes, total_pacientes);
                    op = 1;
                    break;
                }

                if (op == 4) {
                    if (total_pacientes == 0) {
                        printf("\nAinda não há pacientes cadastrados na lista.\n");
                        op = 1;
                        break;
                    }
                    listar_pacientes_por_nome(pacientes, total_pacientes);
                    op = 1;
                    break;
                }

                if (op == 5) {
                    break;  // Voltar ao menu principal
                }
            }
        }

        // Menu da Agenda
        if (op == 2) {
            while (1) {
                op = agenda();

                if (op== 1) {
                    agendar_consulta(pacientes, total_pacientes, total_consultas, &num_consultas);
                    break;  // Voltar ao menu principal
                }
                
                
                if (op == 2) {
                    cancelar_consulta(total_consultas, &num_consultas);
                    break; // Voltar ao menu principal
                }
                
                
                if (op == 3){
                    if (total_pacientes == 0) {
                        printf("\nAinda não há pacientes cadastrados na agenda.\n");
                        op = 1;
                        break;
                    }
                }
                
                if (op == 4) {
                    break;
                }
            }
        }

        // Fim
        if (op == 3) {
            printf("Saindo do sistema...\n");
            break;  // Sai do programa
        }
    }

    return 0;
}
