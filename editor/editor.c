#include "../lista.h"

// Editor.c
int main(int argc, char* argv[]) {
    // confere a quantidade de argumentos passados
    if(argc != 3) {
        printf("Nao foram passados arquivos o suficiente, tente  novamente!");
        exit(1);
    }

    // lê dados do arquivo binário e coloca em uma lista encadeada
    FILE* arquivo_b = fopen(argv[1], "rb");
    if(arquivo_b == NULL) {
        printf("Nao foi possivel abrir o arquivo binario!");
        return 1;
    }
    else {
        int tem_dados = 1;
        while(tem_dados){
            Fruta* nova_fruta = (Fruta*) malloc (1 * sizeof(Fruta));
            tem_dados = fread(&nova_fruta->id, sizeof(int), 1, arquivo_b);
            tem_dados = fread(nova_fruta->nome, sizeof(char), 20, arquivo_b);
            if (tem_dados != 0) incluir(nova_fruta);
        }
    }
    fclose(arquivo_b);
    printf("\nLeitura do arquivo %s realizada com sucesso!", argv[1]);

    // executar enquanto o usuário não escolher sair
    int opcao = 0;
    int modificacao = 0;
    while (opcao != 5) {
        printf("\n\n===== EDITOR =====\n1 - Inserir nova fruta\n2 - Remover fruta \n3 - Exibir fruta \n4 - Gerar arquivo binário atualizado \n5 - Encerrar programa\n");
        scanf("\n%d", &opcao);

        switch(opcao) {
        case 1: {
            // inserir dado
            printf("\n\n===== INSERCAO DE NOVA FRUTA =====");
            Fruta* nova_fruta = (Fruta*) malloc (1 * sizeof(Fruta));
            printf("\nDigite o id da nova fruta: ");
            scanf("%d", &nova_fruta->id);
            printf("Digite o nome da nova fruta: ");
            scanf("%s", nova_fruta->nome);

            // checa se já existe a chave de identificação inserida
            if(!id_existe(nova_fruta->id)) {
                incluir(nova_fruta);
                modificacao++;
                printf("\nFruta %s inserida com sucesso!", nova_fruta->nome);
            }
            else printf("\nEsta chave de identificacao ja esta sendo utilizada!");
        }
        break;

        case 2: {
            // remover dado
            int id = 0;
            printf("\n\n===== REMOCAO DE NOVA FRUTA =====");
            printf("\nDigite o id da fruta que deseja remover: ");
            scanf("%d", &id);
            // checa se o id inserido é válido
            if(id_existe(id)) {
                remover(id);
                modificacao++;
                printf("Fruta removida!");
            }
            else printf("\nNao existe uma fruta com esse id na lista!");
        }
        break;
        
        case 3: {
            // exibir elemento específico
            printf("\n\n===== BUSCAR FRUTA =====");
            int id_pesquisa = 0;
            printf("\nInsira o ID da fruta: ");
            scanf("%d", &id_pesquisa);
            // checa se o id inserido é válido
            if(id_existe(id_pesquisa)) {
                Fruta* aux = buscar(primeiro, id_pesquisa);
                if(aux) {
                    printf("\n\n-- RESULTADO DA BUSCA --");
                    printf("\nid = %d", aux->id);
                    printf("\nnome = %s", aux->nome);
                }
            }
            else printf("\nNao existe uma fruta com esse id na lista!");
        }
        break;

        case 4: {
            // gera novo arquivo binário, com as edições feitas
            FILE* arquivo_atualizado = fopen(argv[2], "wb");
            if(arquivo_atualizado == NULL) {
                printf("Erro, nao foi possivel abrir o arquivo de frutas\n");
                return 1;
            }
            else {
                Fruta* aux = NULL;
                for(aux = primeiro; aux != NULL; aux = aux->proximo) {
                    fwrite(&aux->id, sizeof(int), 1, arquivo_atualizado);
                    fwrite(aux->nome, sizeof(char), 20, arquivo_atualizado);
                }
            }
            fclose(arquivo_atualizado);
            modificacao = 0;
            printf("\nArquivo %s gerado com sucesso!", argv[2]);
        }
        break;

        case 5: {
            // encerrar programa
            if(modificacao) {
                FILE* arquivo_atualizado = fopen(argv[2], "wb");
                if(arquivo_atualizado == NULL) {
                    printf("Erro, nao foi possivel abrir o arquivo de frutas\n");
                    return 1;
                }
                else {
                    Fruta* aux = NULL;
                    for(aux = primeiro; aux != NULL; aux = aux->proximo) {
                        fwrite(&aux->id, sizeof(int), 1, arquivo_atualizado);
                        fwrite(aux->nome, sizeof(char), 20, arquivo_atualizado);
                    }
                }
                fclose(arquivo_atualizado);
            }

            // libera memória
            desalocar();
            printf("\nEncerrando o programa . . .");
        }
        break;

        default: {
            printf("\nOpcao invalida!");
        }
        }
    }
    
    return 0;
}
