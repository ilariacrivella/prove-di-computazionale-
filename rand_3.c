#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  double x;
  int attivo;
}Punto;

typedef struct {
  double dx;
  double dt;
  double L;
}Sistema;

void passo(Punto *s, Sistema *sist) {
  if(s->attivo = 0) {
    return;
  }
  double p = drand48();
  if(p < 0.5) {
    s->x = s->x + sist->dx;
  }else {
    s->x = s->x -sist->dx;
  }
  if(s->x >= sist->L) {
    s->attivo = 0;
  }
  
}
void misura(Punto *s, int nwalks, double t) {
  double mean_x = 0.0;
  double msd = 0.0;
  int attivi = 0;
  for(int i = 0; i < nwalks; i++) {
    mean_x = mean_x + s[i].x;
    msd = mean_x + s[i].x * s[i].x;
    if(s[i].attivo == 1) {
      attivi++;
    }
  }
  mean_x = mean_x / nwalks;
  msd = msd / nwalks;
  double frazione = (double)attivi / nwalks;
  printf("%.10e %.10e %.10e\n", t, mean_x, msd, frazione_attivi);
}

int main(int argc, char *argv[]) {
  if (argc != 6) {
        fprintf(stderr, "Uso: %s nsteps stride nwalks L seed\n", argv[0]);
        return 1;
    }
    int nsteps = atoi(argv[1]);
    int stride = atoi(argv[2]);
    int nwalks = atoi(argv[3]);
    double L = atof(argv[4]);
    int seed = atoi(argv[5]);
    
    if (nsteps < 0 || stride <= 0 || nwalks <= 0 || L <= 0.0) {
        fprintf(stderr, "Errore nei parametri\n");
        return 1;
    }
    
    Sistema sist = {1.0, 1.0, L};
    
    Punto *p = malloc(nwalks * sizeof(Punto));
    if (p == NULL) {
        fprintf(stderr, "Errore: memoria insufficiente\n");
        return 1;
    }

    for(int k = 0; k < nwalks, k++) {
      p[k].x = 0.0;
      p[k].attivo = 1.0;
    }

    srand48(seed);

    for(int n = 0; n <= nsteps; n++) {
      if(n % stride == 0) {
	double t = n * sist.dt;
	misura(p, nwalks, t)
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
	
