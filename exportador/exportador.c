#include "../lista.h"

// Gerador.c
int main(int argc, char* argv[]) {

    if(argc != 3) {
        printf("Não foram passados arquivos o suficiente, tente novamente!");
        exit(1);
    }

    // lê os dados do arquivo binário e armazena-os em uma lista encadeada
    FILE* arquivo_binario = fopen(argv[1], "rb");
    if(arquivo_binario == NULL) {
        printf("Nao foi possivel abrir o arquivo binario!");
        return 1;
    }
    else {
        int tem_dados = 1;
        while(tem_dados) {
            Fruta* nova_fruta = (Fruta*) malloc (1 * sizeof(Fruta));
            tem_dados = fread(&nova_fruta->id, sizeof(int), 1, arquivo_binario);
            tem_dados = fread(nova_fruta->nome, sizeof(char), 20, arquivo_binario);
            if (tem_dados != 0) incluir(nova_fruta);
        }
    }
    fclose(arquivo_binario);
    printf("\nLeitura do arquivo %s realizada com sucesso!", argv[1]);

    // gera novo arquivo de texto
    FILE* arquivo_novo = fopen(argv[2], "w");
    if(arquivo_novo == NULL) {
        printf("Nao foi possivel abrir o arquivo binario!");
        return 1;
    }
    else {
        for(Fruta* f = primeiro; f != NULL; f = f->proximo) {
            fprintf(arquivo_novo, "%d %s\n", f->id, f->nome);
        }
    }
    fclose(arquivo_novo);
    printf("\nArquivo %s gerado com sucesso!", argv[2]);

    // libera memória !!
    desalocar();

    return 0;
}
