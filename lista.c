#include "lista.h"

Fruta* primeiro = NULL;  // Define as variáveis no arquivo fonte
Fruta* ultimo = NULL;

void incluir(Fruta* nova_fruta) {
  // caso a lista esteja vazia
  if(primeiro == NULL) {
    primeiro = nova_fruta;
    ultimo = nova_fruta;
    nova_fruta->anterior = NULL;
    nova_fruta->proximo = NULL;
  }
  // caso a lista já tenha outros elementos
  else {
    Fruta* atual = NULL;
    for(atual = primeiro; atual != NULL && atual->id < nova_fruta->id; atual = atual->proximo){}
    if(atual == primeiro) {
      // caso seja o menor, vira o primeiro da lista
      primeiro->anterior = nova_fruta;
      nova_fruta->proximo = primeiro;
      nova_fruta->anterior = NULL;
      primeiro = nova_fruta;
    }
    else if(atual == NULL) {
      // caso seja o maior vira o último da lista
      ultimo->proximo = nova_fruta;
      nova_fruta->anterior = ultimo;
      nova_fruta->proximo = NULL;
      ultimo = nova_fruta;
    }
    else {
      // caso esteja no meio...
      (atual->anterior)->proximo = nova_fruta;
      nova_fruta->anterior = atual->anterior;
      nova_fruta->proximo = atual;
      atual->anterior = nova_fruta;
    }
  }
}

void remover(int id){
  Fruta* aux = buscar(primeiro, id);

  // remoção caso seja o primeiro elemento
  if(id == primeiro->id){
    primeiro = primeiro->proximo;
    primeiro->anterior = NULL;
  }
  // remoção caso seja o último elemento
  else if(id == ultimo->id){
    ultimo = ultimo->anterior;
    ultimo->proximo = NULL;
  }
  // remoção caso não seja nem o primeiro e nem o último
  else{
    Fruta* aux2 = NULL;
    for(aux2 = primeiro; aux2 != aux; aux2 = aux2->proximo){ }
    (aux2->anterior)->proximo = aux2->proximo;
    (aux2->proximo)->anterior = aux2->anterior;
  }
  free(aux);
}

int id_existe(int id){
  Fruta* aux = NULL;
    for(aux = primeiro; aux != NULL; aux = aux->proximo){
      if(aux->id == id){
        return 1;
      }
    }
    return 0;
}

Fruta* buscar(Fruta* fruta, int id) {
  // Função recursiva de busca
  if(fruta->id == id)
    return fruta;
  else
    return buscar(fruta->proximo, id);
}

void desalocar(){
  Fruta* aux = NULL;
  Fruta* aux2 = NULL;
  for(aux = primeiro; aux != NULL; aux = aux2) {
    aux2 = aux->proximo;
    free(aux);
  }
  primeiro = NULL;
  ultimo = NULL;
}