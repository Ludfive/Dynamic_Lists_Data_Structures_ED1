struct tpLivros {
	int ano,paginas;
	char titulo_livro[100];
	tpLivros *ant,*prox;
	tpAut *pListaAutor;
};

//nova caixa de livros
tpLivros *novacaixaLivro (char titulo[100],int ano,int paginas) { 
	tpLivros *caixa = new tpLivros;
	caixa->ant = NULL;
	strcpy(caixa->titulo_livro,titulo);
	caixa->ano = ano;
	caixa->paginas = paginas;
	caixa->pListaAutor = NULL;
	caixa->prox = NULL;
	return caixa;
}

tpLivros *insereLivroOrdenadamente (tpLivros *livros, char titulo[100], int ano, int paginas) {
    tpLivros *nova = novacaixaLivro(titulo, ano, paginas);
    
    if (livros == NULL) {
        livros = nova;
    } else {
        tpLivros *aux = livros;
        tpLivros *ant = NULL;

        // qual a posição correta para inserção
        while (aux != NULL && strcmp(aux->titulo_livro, titulo) < 0) {
            ant = aux;
            aux = aux->prox;
        }

        // inserir no início
        if (ant == NULL) {
            nova->prox = livros;
            livros->ant = nova;
            livros = nova;
        } else {
            // inserir no meio ou no final
            nova->prox = ant->prox;
            nova->ant = ant;
            ant->prox = nova;
            if (nova->prox != NULL) {
               nova->prox->ant = nova;
            }
        }
    }
    return livros;
}

void exibeLivro(tpLivros *livros) {
   tpLivros *aux = livros;
   printf("\n");
   while (aux != NULL) {
      printf("Livro: %s, Ano: %d, Páginas: %d\n", aux->titulo_livro, aux->ano, aux->paginas);
      aux = aux->prox;
   }
}

// relatorio A
void exibeLivrosAutor(tpLivros *listaLivro) {
    tpLivros *livroAtual = listaLivro;
    
    while (livroAtual != NULL) {
        printf("Livro: %s - Ano de publicacao: %d - Paginas: %d\n", livroAtual->titulo_livro, livroAtual->ano, livroAtual->paginas);
        
        // Exibir autores do livro
        tpAut *autorAtual = livroAtual->pListaAutor;
        while (autorAtual != NULL) {
            printf("Autor: %s, %s\n", autorAtual->pAutor->sobrenome, autorAtual->pAutor->nome);
            autorAtual = autorAtual->prox;
        }

        livroAtual = livroAtual->prox;
    }
}

tpLivros *buscaLivro(char titulo[100], tpLivros *listaLivro) {
	tpLivros *aux = listaLivro;
	while(aux != NULL && stricmp(aux->titulo_livro, titulo) != 0)
		aux = aux->prox;
	return aux;
}

char existeLivro(char titulo[100], tpLivros *listaLivro) {
	tpLivros *aux = listaLivro;
	while(aux != NULL && stricmp(aux->titulo_livro, titulo) != 0)
		aux = aux->prox;
	return aux != NULL;
}

tpLivros *excluiLivro(char titulo[100], tpLivros *listaLivro) {
	tpLivros *livroExcluido;
	
	if(existeLivro(titulo, listaLivro)) {
		livroExcluido = buscaLivro(titulo, listaLivro);
		
		// apagar inicio
		if(listaLivro == livroExcluido) {
			listaLivro = listaLivro->prox;
			if(listaLivro != NULL)
				listaLivro->ant = NULL;
		} else {
			// apagar meio/fim
			livroExcluido->ant->prox = livroExcluido->prox;
			if(livroExcluido->prox != NULL)
				livroExcluido->prox->ant = livroExcluido->ant;
		}
		
		delete(livroExcluido);
	}
	
	return listaLivro;
}
