// importa livros.txt para arquivo binario

struct tpDados{
	int ano,paginas;
	char autores[100],titulo[100],editora[100],livros[100];
};

// Func para ler o arquivo texto e escrever no arquivo binario
void convertToBinario() {
    tpDados dado;
    
    FILE *pt = fopen("livros.txt", "r");
    FILE *ptr = fopen("ArquivoDeLivros.dat", "wb");

    if (pt == NULL || ptr == NULL) {
      printf("Erro ao abrir os arquivos.\n");
      return;
    }

    while (fscanf(pt, "%[^|]|%[^|]|%[^|]|%d|%d\n", &dado.autores, &dado.titulo, &dado.editora, &dado.ano, &dado.paginas) != EOF) {
      fwrite(&dado, sizeof(tpDados), 1, ptr);
    }

    fclose(pt);
    fclose (ptr);
}

// imprime arquivo binario
void printArqBinario() {
    tpDados reg;
    
    FILE *ptr = fopen("ArquivoDeLivros.dat", "rb+");
    
	 if (ptr == NULL) {
        printf("Erro ao abrir o arquivo binário.\n");
        return;
	 }
	 
    fseek(ptr, 0, 0);
    fread(&reg, sizeof(tpDados), 1, ptr);
    
	 while (!feof(ptr)) {
        printf("\n\n\n");
		  printf("%s | %s | %s | %d | %d\n\n", reg.autores, reg.titulo, reg.editora, reg.ano, reg.paginas);
        //printf("%s\n", reg.autores);
        //printf("%s\n",reg.titulo);
		  fread(&reg, sizeof(tpDados), 1, ptr);
    }
    fclose(ptr);
}


void printArqBinarioLivros() {
    tpDados reg;
    
    FILE *ptr = fopen("ArquivoDeLivros.dat", "rb+");
    
	 if (ptr == NULL) {
        printf("Erro ao abrir o arquivo binário.\n");
        return;
	 }
	 
    fseek(ptr, 0, 0);
    fread(&reg, sizeof(tpDados), 1, ptr);
    
	 while (!feof(ptr)) {
        printf("%s\n",reg.titulo);
		  fread(&reg, sizeof(tpDados), 1, ptr);
    }
    fclose(ptr);
}


void desenhaBorda(){
    int i, flag = 0;
    for(i=5; i<115; i=i+2){
        gotoxy(i, 3);
        if(flag == 0){
            flag = 1;
            textcolor(9);
        }
        else{
            flag = 0;
            textcolor(14);
        }
        printf("%c", 174);
    }
    for(i=5; i<115; i=i+2){
        gotoxy(i, 28);
        if(flag == 0){
            flag = 1;
            textcolor(9);
        }
        else{
            flag = 0;
            textcolor(14);
        }
        printf("%c", 174);
    }
    for(i=4;i<28;i++){
        gotoxy(5, i);
        if(i % 2 == 0)
            textcolor(14);
        else
            textcolor(9);
        printf("%c", 174);
    }
    for(i=3;i<29;i++){
        gotoxy(115, i);
        if(i % 2 == 0)
            textcolor(9);
        else
            textcolor(14);
        printf("%c", 174);
    }
    textcolor(15);
}
