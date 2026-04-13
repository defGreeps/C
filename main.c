#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX_PACIENTES 50

typedef struct { // Estrutura de dados do paciente para facilitar os cadastros e atualização de dados
    int id;
    char nome[100];
    int idade;
    float temperatura;
    int nivel_dor;
    int prioridade;
} Paciente;

void Cadastro(Paciente lista[], int *total);
void Dados(Paciente lista[], int total);
void Consulta(Paciente lista[], int total);
void Estatisticas(Paciente lista[], int total);

int main() { // Menu principal
  //variáveis
    int opcao;
    bool menu=true;

    int total_pacientes = 0; // Variável para controlar o número total de pacientes cadastrados, iniciada em 0

    Paciente lista_pacientes[MAX_PACIENTES]; // Declaração do vetor dos pacientes, que armazenará o tipo Paciente (com limite de 50 pacientes)

    
    
    //menu
    do
    {
      printf("1) Cadastro de Pacientes\n");
      printf("2) Dados de Triagem\n");
      printf("3) Estatísticas\n");
      printf("4) Finalizar Programa\n\n");

      printf("Escolha uma opção: \n\n");
    
      scanf("%d", &opcao);
      
        switch (opcao)
        {
          case 1: // Leva para o menu de Cadastro
          Cadastro(lista_pacientes, &total_pacientes);
          break;

          case 2: // Leva para o menu de preenchimento de Dados
          Dados(lista_pacientes, total_pacientes);
          break;

          case 3: // Leva para o menu de estatísticas, onde ficam armazenadas as informações sobre os pacientes
          Estatisticas(lista_pacientes, total_pacientes);
          break;

          case 4: // Encerra o programa
          menu=false;
          break;
        
        default: // Caso digite um número fora das opções
          if (!(opcao >= 1 && opcao <= 4)){
          printf("Número inválido, tente novamente");
          }
        break;
        }
    } while (menu);
    


  return 0;
}

void Cadastro(Paciente lista[], int *total){ // Menu de Cadastro

  int opcao;
  bool menu1=true;
  int i;
  
  Paciente novo_paciente;

  //menu cadastros
  do
  {
    printf("1) Realizar cadastro de paciente\n");
    printf("2) Realizar mudança no cadastro de um paciente\n");
    printf("3) Voltar ao menu principal\n\n");

    printf("Escolha uma opção: ");
    scanf("%d", &opcao);
    while (getchar() != '\n');

    switch (opcao)
    {
      case 1: //cadastro
          printf("Escreva o nome do paciente: \n");
            fgets(novo_paciente.nome, 100, stdin); //Escreve o nome do paciente em até 100 caractéres 
            novo_paciente.nome[strcspn(novo_paciente.nome, "\n")] = 0; //Faz com que o formato fgets ignore os "/n" escritos na linha para que não apareçam no produto final

          printf("Escreva a idade do paciente: \n");
            scanf("%d", &novo_paciente.idade);

          novo_paciente.id=*total + 1; //O ID de um paciente é determinado pela sua ordem de chegada, começando por 1 e indo até 50, essa função adiciona esses numerais
          printf("Cadastrando Paciente ID: %d\n", novo_paciente.id);
          lista[*total] = novo_paciente; //Adiciona o paciente na lista, junto de seu ID para que possa ser identificado depois
          (*total)++;
        break;

      case 2: //alterar cadastro
        if (*total == 0){ //Caso não tenha pacientes registrados
          printf("Não há pacientes registrados.\n\n");
          break;
        }
        
        int id_busca;
        printf("Insira a ID do paciente: ");
        scanf("%d", &id_busca);

        while (getchar() != '\n'); //Previne erro na escrita caso um valor incorreto seja detectado 

        int indice_encontrado = -1; //O total de IDs válidas sempre irá ser maior ou igual a 1, mas pelo "i" sempre começar em 0 usamos essa subtração para equivaler o valor do total com o código

        for (i = 0; i <= *total; i++ ){
          if (lista[i].id == id_busca){ //Procura o valor da ID na Lista para checar se existe
            indice_encontrado = i;
            break;
          } else {
            printf("ID não encontrada, tente novamente\n\n");
            break;
          }
        }
          if (indice_encontrado != -1){
            printf("Insira o novo nome: \n");
            fgets(lista[indice_encontrado].nome, 100, stdin);
            lista[indice_encontrado].nome[strcspn(lista[indice_encontrado].nome, "\n")] = 0;

            int idade; 
            printf("Insira a nova idade: \n");
            scanf("%d", &idade);
            lista[indice_encontrado].idade = idade;
          }

        break;

      case 3: //voltar para o menu 
        menu1=false;
        break;

      default:
        if (!(opcao >= 1 && opcao <= 4)){
          printf("Número inválido, tente novamente\n");
        }
        break;
    }
  } while (menu1);
  


};

void Dados(Paciente lista[], int total){

  int opcao;
  int i;
  bool menu=true;

  Paciente novo_paciente;

  do
  {
    printf("1) Registre os dados do paciente\n");
    printf("2) Atualize os dados do paciente\n");
    printf("3) Voltar ao menu principal\n\n");

    printf("Escolha uma opção: \n");
    scanf("%d", &opcao);

    switch (opcao)
    {
      case 1: //Determinar a temperatura do paciente e seu nível de dor

        if (total == 0){ //Caso não tenha pacientes registrados
          printf("Não há pacientes registrados.\n\n");
          break;
        }
          
        int id_busca;
        printf("Insira a ID do paciente: \n");
        scanf("%d", &id_busca);

        while (getchar() != '\n'); //Previne erro na escrita caso um valor incorreto seja detectado 

        int indice_encontrado = -1; //O total de IDs válidas sempre irá ser maior ou igual a 1, mas pelo "i" sempre começar em 0 usamos essa subtração para equivaler o valor do total com o código

        for (i = 0; i < total; i++ ){
          if (lista[i].id == id_busca){ //Procura o valor da ID na Lista para checar se existe
            indice_encontrado = i;
            break;
          } else {
            printf("ID não encontrada, tente novamente\n\n");
            break;
          }

        }

        if (indice_encontrado != -1){

          printf("Digite a temperatura do paciente: \n");
          scanf("%f", &novo_paciente.temperatura);
          
          if (novo_paciente.temperatura < 36.0 || novo_paciente.temperatura > 40.0){ //Caso a temperatura seja menor que 36 °C ou maior que 40°C considera como inválido
            printf("Valor inválido, insira um número entre 36.0 e 40.0\n\n");
            break;
          }

          lista[indice_encontrado].temperatura = novo_paciente.temperatura;

          printf("Em uma escala de 1 a 10, qual seu nível de dor?: \n");
          scanf("%d", &novo_paciente.nivel_dor);

          if (novo_paciente.nivel_dor < 1 || novo_paciente.nivel_dor > 10) {
              printf("Valor fora dos parâmetros, tente novamente\n\n");
              break;
          }

          lista[indice_encontrado].nivel_dor = novo_paciente.nivel_dor;
      
          lista[indice_encontrado] = novo_paciente; //Adiciona o paciente na lista, junto de seu ID para que possa ser identificado depois
        }

        break;

      case 2: //atualizar dados do
        if (total == 0){ //Caso não tenha pacientes registrados
          printf("Não há pacientes registrados.\n\n");
          break;
        }
        
        printf("Insira a ID do paciente: \n");
        scanf("%d", &id_busca);

        while (getchar() != '\n'); //Previne erro na escrita caso um valor incorreto seja detectado 

        indice_encontrado = -1; //O total de IDs válidas sempre irá ser maior ou igual a 1, mas pelo "i" sempre começar em 0 usamos essa subtração para equivaler o valor do total com o código

        for (i = 0; i < total; i++ ){
          if (lista[i].id == id_busca){ //Procura o valor da ID na Lista para checar se existe
            indice_encontrado = i;
            break;
          } else {
            printf("ID não encontrada, tente novamente\n\n");
            break;
          }
        }

        if (indice_encontrado != -1){

          printf("Digite a nova temperatura do paciente: \n");
          scanf("%f", &novo_paciente.temperatura);
          
          if (novo_paciente.temperatura < 36.0 || novo_paciente.temperatura > 40.0){ //Caso a temperatura seja menor que 36 °C ou maior que 40°C considera como inválido
            printf("Valor inválido, insira um número entre 36.0 e 40.0\n\n");
            break;
          }

          lista[indice_encontrado].temperatura = novo_paciente.temperatura;

          printf("Em uma escala de 1 a 10, qual seu novo nível de dor?: \n");
          scanf("%d", &novo_paciente.nivel_dor);

          if (novo_paciente.nivel_dor < 1 || novo_paciente.nivel_dor > 10) {
              printf("Valor fora dos parâmetros, tente novamente\n\n");
              break;
          }

          lista[indice_encontrado].nivel_dor = novo_paciente.nivel_dor;
      
          lista[indice_encontrado] = novo_paciente; //Adiciona o paciente na lista
        }

        break;

      case 3: // Voltar para o menu
        menu=false;
        break;
    
      default:
        if (!(opcao >= 1 && opcao <= 4)){
          printf("Número inválido, tente novamente\n");
        }
        break;
    }
  } while (menu);
};

void Consulta(Paciente lista[], int total){
printf("Tela de Consulta\n");
};

void Estatisticas(Paciente lista[], int total){
printf("Tela de Estatisticas\n");
};
