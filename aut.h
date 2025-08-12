struct tpAut{
	tpAut *prox;
	tpAutor *pAutor;
};

//nova caixa de lista de aut
tpAut *novaCaixaAut(tpAutor *autor){
	tpAut *caixa = new tpAut;
	caixa->pAutor = autor;
	caixa->prox = NULL;
	return caixa;
}

tpAut *insereAut(tpAut *listaAutores, tpAutor *autor) {
	tpAut *novoAutor = novaCaixaAut(autor);
	if(listaAutores == NULL)
		return novoAutor;
	tpAut *aux = listaAutores;
	while(aux->prox != NULL)
		aux = aux->prox;
	aux->prox = novoAutor;
	return listaAutores;
}

