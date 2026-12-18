#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  double x;
}Punto;

typedef struct {
  double dx;
  double dt;
  double L;
}Sistema;

  void passo(Punto *s, Sistema *sist) {
  double p = drand48();
  double x_nuova = s->x;
  
  if(p < 0.5) {
    x_nuova = s->x + sist->dx;
  }else {
    s->x = s->x - sist->dx;
  }
  if(x_nuova >= -sist->L && x_nuova <= +sist->L) {
    s->x = x_nuova;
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
  printf("%.10e %.10e %.10e\n", t, mean_x, msd);
}

int main(int argc, char *argv[]) {
  if(argc != 6) {
    fprintf(stderr, "Errore %s: parametri errati\n", argv[0]);
    return 1;
  }

  int nsteps = atoi(argv[1]);
  int stride = atoi(argv[2]);
  int nwalks = atoi(argv[3]);
  double L = atof(argv[4]);
  int seed = atoi(argv[5]);

  if(nsteps < 0 || stride <= 0 || nwalks <= 0 || L <= 0.0) {
    fprintf(stderr,"Valori dei parametri errati\n");
    return 1;
  }
  Sistema sist = {1.0, 1.0, L};

  Punto *p = malloc( nwalks *sizeof(Punto));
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
  
  
