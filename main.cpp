#include <stdio.h>
#include <conio2.h>
#include <windows.h>
#include <conio2.h>
#include <locale.h>

#include "arquivo.h"
#include "autores.h"
#include "aut.h"
#include "livros.h"
#include "editoras.h"

// TRABALHO DE LUDMILA SAMBINELLI CESARIO E LAURA FAQUINHA

char menu(){
    system("cls");
    desenhaBorda();
    gotoxy(1, 1);
    printf("\n\n\n\n\n\n\n\t\t\t=======================================================================\n");
    printf("\t\t\t                  ATIVIDADE BIMESTRAL - LIVROS            \n");
    printf("\t\t\t=======================================================================\n");
    printf("\t\t\t   [ A ]  -  Relatório de todos os livros de um Autor\n");
    printf("\t\t\t   [ B ]  -  Relatório de todos os livros de uma Editora\n");
	 printf("\t\t\t   [ C ]  -  Relatório dos nomes de Autores que não possuem livros\n");
    printf("\t\t\t   [ D ]  -  Exclusão de um Livro\n");
	 printf("\t\t\t   [ E ]  -  Alteração do nome e sobrenome de um Autor\n");
    printf("\t\t\t   [ F ]  -  Dados do Arquivo binário\n");
    printf("\t\t\t   [ ESC ]  - Sair\n");
    printf("\t\t\t=======================================================================\n");
    desenhaBorda();

    return toupper(getch());
}


void animacaoInicio(){
    int i;
    textcolor(15);
    system("cls");
	 printf("\n\n\t\t\t\t\t    INICIANDO ATIVIDADE EM...\n");
    for(i=45; i<75; i++){
        gotoxy(i, 10);
        printf("%c", 177);
    }
    gotoxy(45,11);
    printf("%c", 177);
    gotoxy(74,11);
    printf("%c", 177);
    textcolor(8);
    gotoxy(50,11);
    printf("%c%c%c%c", 177, 177, 177, 177);
    gotoxy(50,12);
    printf("%c%c%c%c", 177, 177, 177, 177);
    gotoxy(58,11);
    printf("%c%c%c%c", 177, 177, 177, 177);
    gotoxy(58,12);
    printf("%c%c%c%c", 177, 177, 177, 177);
    gotoxy(66,11);
    printf("%c%c%c%c", 177, 177, 177, 177);
    gotoxy(66,12);
    printf("%c%c%c%c", 177, 177, 177, 177);
    textcolor(15);
    gotoxy(45,12);
    printf("%c", 177);
    gotoxy(74,12);
    printf("%c", 177);
    for(i=45; i<75; i++){
        gotoxy(i, 13);
        printf("%c", 177);
    }
    Sleep(1700);
    textcolor(12);
    gotoxy(72, 3);
    printf("3");
    gotoxy(50,11);
    printf("%c%c%c%c", 177, 177, 177, 177);
    gotoxy(50,12);
    printf("%c%c%c%c", 177, 177, 177, 177);
    Sleep(1700);
    textcolor(14);
    gotoxy(72, 3);
    printf("2");
    gotoxy(58,11);
    printf("%c%c%c%c", 177, 177, 177, 177);
    gotoxy(58,12);
    printf("%c%c%c%c", 177, 177, 177, 177);
    Sleep(1700);
    textcolor(10);
    gotoxy(72, 3);
    printf("1");
    gotoxy(66,11);
    printf("%c%c%c%c", 177, 177, 177, 177);
    gotoxy(66,12);
    printf("%c%c%c%c\n\n", 177, 177, 177, 177);
    textcolor(15);
    Sleep(1700);
    gotoxy(72, 3);
    printf("0 !\n\n\n\n\n\n\n\n");

}

// criar lista de autores
void criaListaAutor(descTpAutor &listaAutor, tpLivros *livro, char autores[100]) {
	char sobrenome[50], nome[50];
	int i = 0, j;
	tpAutor *autor;
	
	while (i < strlen(autores)) {
		j = 0;
		while (i < strlen(autores) && autores[i] != ',') {
			sobrenome[j++] = autores[i++];
		}
		sobrenome[j] = '\0'; 
		i++; 
		j = 0;
		while (i < strlen(autores) && autores[i] != ';') {
			nome[j++] = autores[i++];
		}
		nome[j] = '\0'; 
		i++; // para avançar além do ;

		autor = insereAutor(listaAutor, sobrenome, nome);
		livro->pListaAutor = insereAut(livro->pListaAutor, autor);
	}
}

// constuindo a lista dinamica
void constroiEstruturaDinamica(descTpAutor &listaAutor, tpDescritor &listaEditora) {  
	FILE *file = fopen("ArquivoDeLivros.dat", "rb");
	
	if (file == NULL) {
		printf("Erro ao abrir o arquivo binário.\n");
		return;
	}

	tpDados dado;
	tpEditora *editora;
	tpLivros *livro;
	
	fread(&dado, sizeof(tpDados), 1, file);
	while (!feof(file)) {
		insereEditora(listaEditora, dado.editora);
		
		editora = retornaEditora(listaEditora, dado.editora);
		editora->listaLivros = insereLivroOrdenadamente(editora->listaLivros, dado.titulo, dado.ano, dado.paginas);
		
		livro = buscaLivro(dado.titulo, editora->listaLivros);
		criaListaAutor(listaAutor, livro, dado.autores);
		
		fread(&dado, sizeof(tpDados), 1, file);	
	}
	
	fclose(file);
}

// exclusao
void exclusaoBinaria(char titulo[100]) {
	FILE *file = fopen("ArquivoDeLivros.dat", "rb+");
	fseek(file, 0, 0);
	
	if (file == NULL) {
		printf("Erro ao abrir o arquivo binário.\n");
		return;
	}
	
	// busca posicao
	tpDados dado;
	int pos = 0;
	fread(&dado, sizeof(tpDados), 1, file);
	while (!feof(file) && strcmp(dado.titulo, titulo) != 0) {		
		pos++;
		fread(&dado, sizeof(tpDados), 1, file);	
	}
	
	int contAux = 0;
	FILE *fileAux = fopen("Temp.dat", "wb");
	fseek(file, 0, 0);
	fread(&dado, sizeof(tpDados), 1, file);
	while(!feof(file)) {
		if(contAux != pos) {
			fwrite(&dado, sizeof(tpDados), 1, fileAux);
		}
		fread(&dado, sizeof(tpDados), 1, file);
		contAux++;
	}
	
	fclose(file);
	fclose(fileAux);
	
	remove("ArquivoDeLivros.dat");
	rename("Temp.dat", "ArquivoDeLivros.dat");
}

int excluiLivroMain(char titulo[100], tpDescritor listaEditora) {
	tpEditora *editoraAux;
	printf("Buscando titulo: %s...\n", titulo);
	if(existeLivroEditora(titulo, listaEditora)) {
		editoraAux = buscaEditoraLivro(titulo, listaEditora);
		
		exclusaoBinaria(titulo);
		editoraAux->listaLivros = excluiLivro(titulo, editoraAux->listaLivros);
		return 201;
	}
	return 500;
}

void chamadaExcluirLivro(tpDescritor listaEditora) {
	char titulo[100];
	int retorno;
	printf("\Arquivo Binario:\n");
	printArqBinarioLivros();
	printf("\nDigite o livro que deseja excluir: ");
	gets(titulo);
	
	retorno = excluiLivroMain(titulo, listaEditora);
	if(retorno == 201) {
		printf("\nLivro excluido com sucesso\n");
		printArqBinarioLivros();	
	} else if(retorno == 500) {
		printf("Livro nao encontrado\n");
	}
	getch();
}

// relatorios
// relatorio dos livros de cada autor
void geraRelatorioLivrosPorAutor(descTpAutor listaAutor) {
    tpAutor *autorAtual = listaAutor.inicio;

    while (autorAtual != NULL) {
        printf("\nAutor: %s, %s\n", autorAtual->sobrenome, autorAtual->nome);

        // lendo todos os livros
        FILE *file = fopen("ArquivoDeLivros.dat", "rb");
        if (file == NULL) {
            printf("Erro ao abrir o arquivo binário.\n");
            return;
        }

        tpDados dado;
        fread(&dado, sizeof(tpDados), 1, file);
        while (!feof(file)) {
            // se o autor atual está associado ao livro
            if (strstr(dado.autores, autorAtual->sobrenome) && strstr(dado.autores, autorAtual->nome)) {
                printf("  Livro: %s, Ano: %d, Páginas: %d\n", dado.titulo, dado.ano, dado.paginas);
            }
            fread(&dado, sizeof(tpDados), 1, file);
        }

        fclose(file);
        autorAtual = autorAtual->prox;
        printf("\n");
    }
}

 bool autorPossuiLivro(tpAutor *autor, tpDescritor listaEditora) {
    tpEditora *editoraAtual = listaEditora.inicio;

    while (editoraAtual != NULL) {
        tpLivros *livroAtual = editoraAtual->listaLivros;

        while (livroAtual != NULL) {
            tpAut *autorLivroAtual = livroAtual->pListaAutor;

            while (autorLivroAtual != NULL) {
                if (autorLivroAtual->pAutor == autor) {
                    return true;
                }
                autorLivroAtual = autorLivroAtual->prox;
            }

            livroAtual = livroAtual->prox;
        }

        editoraAtual = editoraAtual->prox;
    }

    return false;
}

// gerar o relatório de todos os nomes de autores que n possuem livros
void geraRelatorioAutoresSemLivros(descTpAutor listaAutor, tpDescritor listaEditora) {
    tpAutor *autorAtual = listaAutor.inicio;

    while (autorAtual != NULL) {
        if (!autorPossuiLivro(autorAtual, listaEditora)) {
            printf("\nAutor sem livro: %s, %s\n", autorAtual->sobrenome, autorAtual->nome);
        }

        autorAtual = autorAtual->prox;
    }
}

// alteracao no arq binario
void alteraNomeAutorArquivoBinario(tpAutor *autor, char novoNome[50], char novoSobrenome[50]) {
    FILE *file = fopen("ArquivoDeLivros.dat", "rb+");
    if (file == NULL) {
        printf("Erro ao abrir o arquivo binario.\n");
        return;
    }
    tpDados dado;
    fread(&dado, sizeof(tpDados), 1, file);

    while (!feof(file)) {
        if (strstr(dado.autores, autor->sobrenome) && strstr(dado.autores, autor->nome)) {
            strcpy(dado.autores, novoSobrenome);
            strcat(dado.autores, ", ");
            strcat(dado.autores, novoNome);

            fseek(file, -sizeof(tpDados), SEEK_CUR);
            fwrite(&dado, sizeof(tpDados), 1, file);

            printf("\nNome e sobrenome do autor alterados com sucesso no arquivo binario e na lista!\n");
            break;
        }

        fread(&dado, sizeof(tpDados), 1, file);
    }

    fclose(file);
}

void listarAutoresComIndice(descTpAutor listaAutor) {
    int indice = 1;
    tpAutor *autorAtual = listaAutor.inicio;

    printf("\nLista de Autores:\n");
    while (autorAtual != NULL) {
        printf("%d. %s, %s\n", indice, autorAtual->sobrenome, autorAtual->nome);
        autorAtual = autorAtual->prox;
        indice++;
    }
}

// alteracao na lista
void alteraNomeSobrenome(descTpAutor &listaAutor) {
    int indiceEscolhido;
    char novoNome[50], novoSobrenome[50];

    listarAutoresComIndice(listaAutor);

    printf("\nDigite o indice do autor que deseja alterar: ");
    scanf("%d", &indiceEscolhido);

    tpAutor *autorAtual = listaAutor.inicio;
    int indiceAtual = 1;

    while (autorAtual != NULL && indiceAtual < indiceEscolhido) {
        autorAtual = autorAtual->prox;
        indiceAtual++;
    }

    if (autorAtual != NULL) {
        printf("Autor escolhido: %s, %s\n", autorAtual->sobrenome, autorAtual->nome);

        printf("\nDigite o novo nome do autor: ");
        scanf(" %[^\n]", novoNome);

        printf("Digite o novo sobrenome do autor: ");
        scanf(" %[^\n]", novoSobrenome);

        alteraNomeAutorArquivoBinario(autorAtual, novoNome, novoSobrenome);

        printArqBinario();
        getch();

        strcpy(autorAtual->nome, novoNome);
        strcpy(autorAtual->sobrenome, novoSobrenome);

        printf("\nNome e sobrenome do autor alterados com sucesso!\n");
    } else {
        printf("\nIndice de autor invalido!\n");
    }
}


int main(void) {
    animacaoInicio();
    descTpAutor listaAutor;
    listaAutor.inicio = NULL;
    tpDescritor listaEditora;
    inicializaDescritor(listaEditora);
    tpLivros *listaLivro;
    char op;
    // cria arquivo binario
    convertToBinario();
    setlocale(LC_ALL, "Portuguese");
    
    // cria estrutura de dados
    constroiEstruturaDinamica(listaAutor, listaEditora);
    
    op = menu();
    while(op != 27) {
        system("cls");
        switch(op){
            case 'A':
                 printf("\t\t\t* Todos os livros (todos os dados) de cada autor:\n");
                 geraRelatorioLivrosPorAutor(listaAutor);
                 getch();
                 break;

            case 'B':
                printf("\t\t\t* Todos os livros (todos os dados) de cada editora\n");
                exibeEditora(listaEditora);
                getch();
                break;
            case 'C':
                printf("\t\t\t* Todos os nomes de autores que não possuem livro:\n");
                geraRelatorioAutoresSemLivros(listaAutor, listaEditora);
                getch();
                break;

            case 'D':
                printf("Excluir um livro\n");
					 chamadaExcluirLivro(listaEditora);
                break;
            case 'E':
                printf("\t\t\t* Deseja alterar algum nome?[S/N]\n");
                if(toupper(getche())=='S')
                {
                	alteraNomeSobrenome(listaAutor);
					 }
					 else
					 	getch();
                break;
            case 'F':
                printf("\t\t\t* Dados do arquivo binário\n");
					 printArqBinario();
					 getch();
                break;
        }
        
        op = menu(); 
    }

    
    //exibeEditora(listaEditora);
    //exibeAutor(listaAutor);
    return 0;
}

