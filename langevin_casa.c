#include <math.h>
#include <string.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

#define PI 3.141592653589793

typedef struct {
  double x;
  double v;
}Punto;

typedef struct {
  double dt; //Questo è sempre costante, decido io quanto vale
  double gamma;
  double kT; //Costante di Boltzmann k_B T
}Sistema;

double gaussian(void) {
  double z1 = drand48();
  double z2 = drand48();

  while(z1 == 0.0) { //Ciclo quando la funzione è chiamata + volte e tiene tutto in RAM
    z1 = drand48();
  }

  double R = sqrt(-2.0 * log(z1)) * cos(2.0 * PI * z2); //Box Muller coordinate polari
  return R;
}
    
//Eulero(adatto per Langevin)

void passo(Punto *p, Sistema *sist) {
  double R = gaussian(); //a ogni funzione vanno definite tutte le variabili di nuovo
  p->x = p->x + p->v * sist->dt;
  double attrito = -sist->gamma * p->v * sist->dt;
  double rumore = sqrt(2.0 * sist->gamma * sist->kT * sist->dt) * R;

  p->v = p->v + attrito + rumore;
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
    int main(int argc, char* argv[]) {
    if (argc != 9) {
      fprintf(stderr, "Errore: %s Parametri errati\n", argv[0]);
      return 1;
    }

    Sistema sist;
    sist.dt = atof(argv[1]);
    int nsteps = atoi(argv[2]);
    int stride = atoi(argv[3]);
    int nwalks = atoi(argv[4]);
    double v0 = atof(argv[5]);
    sist.gamma = atof(argv[6]);
    sist.kT = atof(argv[7]);
    int seed = atoi(argv[8]);

    if(sist.dt <= 0.0 || nsteps <= 0 || stride <= 0 || nwalks <= 0 || sist.gamma <= 0.0 || sist.kT < 0.0) {
      fprintf(stderr, "Errore: questi parametri non possono essere negativi\n");
      return 1;
    }

    Punto *p = malloc(nwalks *sizeof(Punto));
    if (p == NULL) {
      fprintf(stderr, "Errore: memoria insufficiente\n");
      return 1;
    }

    for(int k = 0; k < nwalks; k++) { //Per occupare la memoria, k<nwalks
      p[k].x = 0.0;
      p[k].v = v0;

    }

    srand48(seed); //Inizializza drand(48)
    for(int n = 0; n <= nsteps; n++) {
      if (n % stride == 0) {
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
		  
		  
