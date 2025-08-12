struct tpAutor{
	char sobrenome[100], nome[100];
	tpAutor *prox;
};

struct descTpAutor {
	tpAutor *inicio;
};

tpAutor *novaCaixaAutor (char sobrenome[100], char nome[100]){
	tpAutor *caixa = new tpAutor;
	strcpy(caixa->sobrenome, sobrenome);
	strcpy(caixa->nome, nome);
	caixa->prox = NULL;
	return caixa;
}

tpAutor *insereAutor (descTpAutor &descAutor, char sobrenome[100], char nome[100]) {
	tpAutor *aux = descAutor.inicio;
	tpAutor *novo = novaCaixaAutor(sobrenome, nome);
	if (aux == NULL) {
		descAutor.inicio = novo;  // adicionando nova caixa para o descAutor.inicio
	} else {
		while (aux->prox != NULL)
			aux = aux->prox;
		aux->prox = novo;
	}
	return novo;
}

void exibeAutor (descTpAutor descAutor) {
	tpAutor *aux = descAutor.inicio;
	printf("\n");
	while (aux != NULL) {
		printf("Autor: %s, %s\n", aux->sobrenome, aux->nome);
		aux = aux->prox;
	}
}

char existeAutor(char sobrenome[100], char nome[100], descTpAutor descAutor) {
	tpAutor *aux = descAutor.inicio;
	while(aux != NULL && stricmp(sobrenome, aux->sobrenome) != 0 && stricmp(nome, aux->nome) != 0)
		aux = aux->prox;
	return aux != NULL;
}

tpAutor *buscaAutor(char sobrenome[100], char nome[100], descTpAutor descAutor) {
	tpAutor *aux = descAutor.inicio;
	while(aux != NULL && stricmp(sobrenome, aux->sobrenome) != 0 && stricmp(nome, aux->nome) != 0)
		aux = aux->prox;
	return aux;
}

void alteraAutor(char sobrenome[100], char nome[100], tpAutor *autor) {
	strcpy(autor->nome, nome);
	strcpy(autor->sobrenome, sobrenome);
}
