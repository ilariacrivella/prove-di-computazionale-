#include <math.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct sito {
  int i, j;
  int occupato;
  int cluster_id;
  struct sito *next;
}Sito;

void genera(Sito *reticolo, int L, double p) {
  for(int j = 0; j < L; j++) {
    for(int i = 0; i < L; i++) {
      
      Sito *s = &reticolo[i + j * L];
      s->i = i;
      s->j = j;
      s->occupato = (drand48() < p);
      s->cluster_id  = -1;
      s->next = NULL;
    }
  }
}

void aggiungi_in_coda(Sito **coda, Sito *nuovo) {
  nuovo->next = NULL;
  (*coda)->next = nuovo;
  *coda = nuovo;
}
int esplora_cluster(Sito *reticolo, Sito *testa, int L, int id, int *percola) {
      Sito *coda = testa;
      int taglia = 0;
      int sinistra = 0, destra = 0, alto = 0, basso = 0;
      testa->cluster_id = id;
      testa->next = NULL;
      
      for(Sito *corrente = testa; corrente != NULL; corrente = corrente->next) {
      taglia++;
      if(corrente->i == 0) sinistra = 1;
      if(corrente->i == L - 1) destra = 1;
      if(corrente->j == 0) alto = 1;
      if(corrente->j == L - 1) basso = 1;
      
      int di[4] = {-1, +1, 0, 0};
      int dj[4] = {0, 0, -1, +1};
      for(int k = 0; k < 4; k++) {
	int vi = corrente->i + di[k];
	int vj = corrente->j + dj[k];
	if(vi < 0 || vi >= L || vj < 0 || vj >= L) continue;
	Sito *vicino = &reticolo[vi + vj * L];
	if(vicino->occupato && vicino->cluster_id == -1) {
	  vicino->cluster_id = id;
	  aggiungi_in_coda(&coda, vicino);
	}
      }
    }
    *percola = (sinistra && destra) || (alto && basso);
    return taglia;
  }

  int main(int argc, char *argv[]) {
    if(argc != 5) {
      fprintf(stderr, "Errore %s: parametri errati\n", argv[0]);
      return 1;
    }

    int L = atoi(argv[1]);
    double p = atof(argv[2]);
    int nreal = atoi(argv[3]);
    int seed = atoi(argv[4]);

    if(L == 0 || nreal <= 0 || p < 0.0 || p > 1.0) {
      fprintf(stderr, "Parametri negativi\n");
      return 1;
    }

    Sito *reticolo = malloc(L * L *sizeof(Sito));
    if(reticolo == NULL) {
      fprintf(stderr, "Memoria insufficiente\n");
      return 1;
    }

    double *conteggi = calloc (L * L + 1, sizeof(double));
    if(conteggi == NULL) {
      fprintf(stderr, "Memoria insufficiente\n");
      return 1;
    }

    srand48(seed);
    for(int r = 0; r < nreal; r++) {
      genera(reticolo, L, p);
      int id = 0;
      int taglia, percola;

      for(int idx = 0; idx < (L * L); idx++) {
	if(reticolo[idx].occupato && reticolo[idx].cluster_id == -1) {
	  id++;
	  taglia = esplora_cluster(reticolo, &reticolo[idx], L, id, &percola);

      
	  if(!percola) {
	    conteggi[taglia]++;
	  }
	}
      }
      
      for(int s = 1; s <= (L * L); s++) {
	double ns = conteggi[s] / (nreal * L * L);
	if(conteggi[s] > 0) {
	  printf("%d %.10e\n", s, ns);
	}
      }
      
      free(conteggi);
      free(reticolo);
      return 0;
    }
  }
    

