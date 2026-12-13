#include "../lista.h"

// LEITURA ARQUIVOS -> https://linguagemc.com.br/arquivos-em-c-categoria-usando-arquivos/
// http://wiki.icmc.usp.br/images/1/1c/SCC060702219Matheus.pdf  <<<<

// Gerador.c
int main(int argc, char* argv[]) {

    // confere a quantidade de argumentos passados
    if(argc != 3){
        printf("Nao foram passados arquivos o suficiente, tente novamente!");
        exit(1);
    }

    // lê os dados do arquivo de texto e armazena-os em uma lista encadeada
    FILE* arquivo_texto = fopen(argv[1], "r");
    if(arquivo_texto == NULL) {
        printf("Erro, nao foi possivel abrir o arquivo de frutas\n");
        return 1; // encerra execução do código em caso de falha!
    }
    else {
        primeiro = NULL;
        ultimo = NULL;
        while(!feof(arquivo_texto)) {
            Fruta* nova_fruta = (Fruta*) malloc (1 * sizeof(Fruta));
            fscanf(arquivo_texto, "%d", &nova_fruta->id);
            fscanf(arquivo_texto, "%s", nova_fruta->nome);
            incluir(nova_fruta);
        }
    }
    fclose(arquivo_texto);
    printf("\nLeitura do arquivo %s realizada com sucesso!", argv[1]);

    // gera arquivo binário com os dados da lista
    FILE* arquivo_binario = fopen(argv[2], "wb");
    if(arquivo_binario == NULL) {
        printf("Nao foi possivel abrir o arquivo binario!");
        return 1;
    }
    else {
        for(Fruta* f = primeiro; f != NULL; f = f->proximo){
            fwrite(&f->id, sizeof(int), 1, arquivo_binario);
            fwrite(f->nome, sizeof(char), 20, arquivo_binario);
        }
    }
    fclose(arquivo_binario);
    printf("\nArquivo binario %s gerado com sucesso!", argv[2]);

    // libera memória
    desalocar();

    return 0;
}
