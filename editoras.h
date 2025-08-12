struct tpEditora{
	char nomeEditora[50];
	tpEditora *prox;
	tpLivros *listaLivros;
};

struct tpDescritor{
	tpEditora *inicio,*fim;
	int qtd;
};

//como é estrutura,precisa inicializar o descritor
void inicializaDescritor (tpDescritor &desc){
	desc.inicio = desc.fim = NULL;
	desc.qtd = 0;
}

//nova caixa de editora
tpEditora *novacaixaEditora (char nome[50]){ 
	tpEditora *caixa = new tpEditora;
	strcpy(caixa->nomeEditora,nome);
	caixa->listaLivros = NULL;
	caixa->prox = NULL;
	return caixa;
}

char existeEditora(tpDescritor listaEditora, char nome[50]) {
	tpEditora *aux = listaEditora.inicio;
	while(aux != NULL && stricmp(aux->nomeEditora, nome) != 0)
		aux = aux->prox;
	return aux != NULL;
}

tpEditora *retornaEditora(tpDescritor desc, char nome[50]) {
	tpEditora *aux = NULL;
	if(existeEditora(desc, nome)) {
		aux = desc.inicio;
		while(aux != NULL && stricmp(aux->nomeEditora, nome) != 0)
			aux = aux->prox;
	}
	return aux;
}

// insere uma editora de forma ordenada
void insereEditora (tpDescritor &desc, char nome[50]) {
    tpEditora *nova;
	if(!existeEditora(desc, nome)) {
		nova = novacaixaEditora(nome);
	    // Caso a lista esteja vazia
	    if (desc.inicio == NULL) {
	      desc.inicio = desc.fim = nova;
	    } else if (strcmp(nome, desc.inicio->nomeEditora) < 0) {
	      // inserir no início se for menor que o primeiro elemento
	      nova->prox = desc.inicio;
	      desc.inicio = nova;
	    } else if (strcmp(nome, desc.fim->nomeEditora) > 0) {
	      // Inserir no final se for maior que o último elemento
	      desc.fim->prox = nova;
	      desc.fim = nova;
	    } else {
	      // Inserir no meio da lista
	      tpEditora *aux = desc.inicio;
	      while (aux->prox != NULL && strcmp(aux->prox->nomeEditora, nome) < 0) {
	         aux = aux->prox;
	      }
	      nova->prox = aux->prox;
	      aux->prox = nova;
	    }
	    desc.qtd++;
    }
}

// relatorio de editoras com todos os seus livros(e dados)
void exibeEditora (tpDescritor desc) {
    tpEditora *aux = desc.inicio;
    tpLivros *livros;
    tpAut *autores;
    
   while (aux != NULL) {
    printf("\n");
	 printf("EDITORA: %s\n", aux->nomeEditora);
    livros = aux->listaLivros;
	while(livros != NULL) {
		printf("\nLivro: %s - Ano de publicacao: %d - Paginas: %d\n", livros->titulo_livro, livros->ano, livros->paginas);
		printf("\nAutores do livro:\n");
		autores = livros->pListaAutor;
		while(autores != NULL) {
			printf("Autor: %s, %s\n", autores->pAutor->sobrenome, autores->pAutor->nome);
			autores = autores->prox;
		}
		
		livros = livros->prox;
	}
    aux = aux->prox;
   }
}

tpLivros *buscaLivroEditora(char titulo[100], tpDescritor descritor) {
	tpEditora *aux = descritor.inicio;
	tpLivros *livroAux = NULL;
	
	while(aux != NULL && livroAux == NULL) {
		livroAux = aux->listaLivros;
		livroAux = buscaLivro(titulo, livroAux);
		if(livroAux == NULL)
			aux = aux->prox;
	}
	
	return livroAux;
}

tpEditora *buscaEditoraLivro(char titulo[100], tpDescritor descritor) {
	tpEditora *aux = descritor.inicio;
	tpLivros *livroAux = NULL;
	
	while(aux != NULL && livroAux == NULL) {
		livroAux = aux->listaLivros;
		livroAux = buscaLivro(titulo, livroAux);
		if(livroAux == NULL)
			aux = aux->prox;
	}
	
	return aux;
}

char existeLivroEditora(char titulo[100], tpDescritor descritor) {
	tpEditora *aux = descritor.inicio;
	tpLivros *livroAux = NULL;
	
	while(aux != NULL && livroAux == NULL) {
		livroAux = aux->listaLivros;
		livroAux = buscaLivro(titulo, livroAux);
		if(livroAux == NULL)
			aux = aux->prox;
	}
	
	return livroAux != NULL;
}
