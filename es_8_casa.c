#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
  int x;
  int attiva;
  int t_cattura;
}Camminatore;

void tentativo_passo(Camminatore *c, double p, int t_attuale) {
  if(c->attiva == 0) {
    return; //LA funzione non fa nulla
  }

  if(drand48() < p) {
    c->x++;
  } else{
    c->x--;
  }

  if(c->x == 0) {
    c->attiva = 0;
    c->t_cattura = t_attuale;
  }
} 
  double media_sopravvissuti(Camminatore *c, int N, int *n_attivi) {
    double somma = 0.0;
    *n_attivi = 0;

    for(int k = 0; k < N; k++) {
      if(c[k].attiva == 1) {
	(*n_attivi)++;
	somma += c[k].x;
      }
    }

    if(*n_attivi == 0) {
      return 0.0;
    }

    return somma / (*n_attivi);
  }

  int main(int argc, char *argv[]) {
    if(argc != 7) {
      fprintf(stderr, "Errore %s: parametri errati\n", argv[0]);
      return 1;
    }

    int N = atoi(argv[1]);
    int x0 = atoi(argv[2]);
    double p = atof(argv[3]);
    int nsweeps = atoi(argv[4]);
    int stride = atoi(argv[5]);
    int seed = atoi(argv[6]);

    if(N <= 0 || x0 <= 0 || p < 0.0 || p > 1.0 || nsweeps < 0 || stride <= 0) {
      fprintf(stderr, "Valori dei parametri errati\n");
      return 1;
    }

    Camminatore *c = malloc(N * sizeof(Camminatore));
    if(c == NULL) {
      fprintf(stderr, "Memoria insufficiente\n");
      return 1;
    }

    srand48(seed);
    for(int i = 0; i < N; i++) {
      c[i].x = x0;
      c[i].attiva = 1;
      c[i].t_cattura = -1;
    }

    for(int n = 0; n <= nsweeps; n++) {
      if(n % stride == 0) {
	int n_attivi;
	double x_medio  = media_sopravvissuti(c, N, &n_attivi);
	double frazione = (double)n_attivi / N;
      
	printf("%.10e %.10e %.10e\n", (double)n, frazione, x_medio);
      }
      if(n < nsweeps) {
	for(int i = 0; i < N; i++) {
	int k = (int)(N * drand48());
	tentativo_passo(&c[k], p, n + 1);
      }
    }
    }
    free(c);
    return 0;
  }
       
    
  
  
