#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int
analisar_arquivo(const char *caminho_arquivo)
  {
  FILE *arquivo = fopen(caminho_arquivo, "rb");

  if (arquivo == NULL)
    {
    printf("nao foi possivel abrir o arquivo");
    return 0;
    }

  int caractere;
  int identificador = 0;

  while ((caractere = fgetc(arquivo)) != EOF)
    {
    int contador = 0;

    if ((caractere & 0x80) == 0x00)
      {
      contador = 1;
      }

    if ((caractere & 0xE0) == 0xC0)
      {
      contador = 2;
      }

    if ((caractere & 0xF0) == 0xE0)
      {
      contador = 3;
      }

    if ((caractere & 0xF8) == 0xF0)
      {
      contador = 4;
      }

    if (contador > identificador)
      {
      identificador = contador;
      }
    }

  fclose(arquivo);
  return identificador;
  }

int
main(int quantidade_argumentos, char *argumentos[])
  {
  if (quantidade_argumentos != 2)
    {
    fprintf(stderr, "uso: %s <caminho_do_arquivo>\n", argumentos[0]);
    return 1;
    }

  int byte = analisar_arquivo(argumentos[1]);

  if (byte == 1)
    {
    printf("ASCII/Unicode 1 Byte\n");
    }

  if (byte > 1)
    {
    printf("Unicode %d Byte\n", byte);
    }

  return 0;
  }