#include <math.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  double x;
}Punto;

typedef struct {
  double dx;
  double dt;
}Sistema;

void passo(Punto *s, Sistema *sist) {
  double p = drand48();

  if (p < 0.5) {
    s->x = s->x + sist->dx;
  } else {
    s->x = s->x - sist->dx;
  }
}

void misura(Punto *s, int nwalks, double t) {
  double mean_x = 0.0;
  double msd = 0.0;

  for(int i = 0; i < nwalks; i++) {
    mean_x = mean_x + s[i].x;
    msd = msd + s[i].x * s[i].x;
  }
  mean_x = mean_x / nwalks;
  msd = msd / nwalks;
  //Stampa qui , dato che sono valori di questa funzione definita ora
  printf("%.10e %.10e %.10e\n", t, mean_x, msd);
  
}

int main(int argc, char* argv[]) {
  if (argc != 5) {
    fprintf(stderr, "Errore: %s parametri errati\n", argv[0]);
    return 1;
  }

  int nsteps = atoi(argv[1]);
  int stride = atoi(argv[2]);
  int nwalks = atoi(argv[3]);
  int seed = atoi(argv[4]);

  if(nsteps < 0 || stride <= 0 || nwalks <=0) {
    fprintf(stderr, "Questi parametri devono essere positivi\n");
    return 1;
  }

  Sistema sist = {1.0, 1.0}; //dt = 1, dx = 1

  Punto *p = malloc(nwalks * sizeof(Punto));
  if (p == NULL) {
    fprintf(stderr, "Memoria insufficiente\n");
    return 1;
  }

  for(int k = 0; k < nwalks; k++) {
    p[k].x = 0.0;
  }

  srand48(seed);
  for(int n = 0; n <= nsteps; n++) {
    if (n % stride == 0) {
      double t = n * sist.dt;
      misura(p, nwalks, t);
    }
    if (n < nsteps) {
      for(int k = 0; k < nwalks; k++) {
	passo(&p[k], &sist);
      }
    }
  }
  free(p);
  return 0;
}
      
