#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef struct {
  double x;
}Punto;

typedef struct {
  double dx;
  double dt;
  double p_destra;
}Sistema;

void passo(Punto *s, Sistema *sist) {
  double p = drand48();

  if(p < 0.5) {
    s->x = s->x + sist->dx;
  }else {
    s->x = s->x - sist->dx;
  }
}
void misura(Punto *s, int nwalks, double t) {
  double mean_x = 0.0;
  double mean_x2 = 0.0;

  for(int i = 0; i < nwalks; i++) {
    mean_x = mean_x + s[i].x;
    mean_x2 = mean_x2 + s[i].x * s[i].x;
  }
  
  mean_x = mean_x / nwalks;
  mean_x2 = mean_x2 / nwalks;

  double var_x = mean_x2 - mean_x * mean_x;
  printf("%.10e %.10e %.10e\n", t, mean_x, var_x);
}

int main(int argc, char *argv[]) {
  if(argc != 6) {
    fprintf(stderr,"Errore %s: parametri errati\n", argv[0]);
    return 1;
  }

  int nsteps = atoi(argv[1]);
  int stride = atoi(argv[2]);
  int nwalks = atoi(argv[3]);
  double p_destra = atof(argv[4]);
  int seed = atoi(argv[5]);

  if(nsteps < 0 || stride <= 0 || nwalks <= 0 || p_destra < 0.0 || p_destra > 1.0) {
    fprintf(stderr, "Valori errati per questi parametri\n");
    return 1;
  }
  
  Sistema sist = {1.0, 1.0, p_destra};

  Punto *p = malloc(nwalks * sizeof(Punto));

  if(p == NULL) {
    fprintf(stderr, "Memoria insufficiente\n");
    return 1;
  }

  for(int k = 0; k < nwalks; k++) {
    p[k].x = 0.0;
  }

  srand48(seed);

  for(int n = 0; n <= nsteps; n++) {
    if(n % stride == 0) {
      double t = n * sist.dt;
      misura(p, nwalks, t);
    }
    if(n < nsteps) {
      for(int k = 0; k < nwalks; k++) {
	passo(&p[k], &sist);
      }
    }
  }
  free(p);
  return 0;
}
