#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#define M 1.0
#define G 9.81
#define PI 3.14159265358979323846

typedef struct {
  double x;
  double v;
}Punto;

typedef struct {
  double gamma;
  double Omega;
  double dt;
  double f;
}Sistema;

typedef Punto (*Accelerazione) (double t, Punto s, const Sistema *sist);

typedef void (*Integratore) (double t, Punto *s, const Sistema *sist, Accelerazione *f);

Punto oscillatore (double t, Punto s, const Sistema *sist) {
  Punto d = {s.v, -s.x -(s.x * s.x * s.x) -sist->gamma * s.v + sist->f * cos(sist->Omega *t)};
  return d;
}

double Energia(Punto s, const Sistema *sist) {
  double Ec = 0.5 * s.v * s.v;
  double Ep = - 0.5 * (s.x * s.x) + 0.25 * (s.x * s.x * s.x * s.x);

  return Ec + Ep;
}

void rk4(double t, Punto *s, const Sistema *sist, Accelerazione f) {
  Punto tmp;

  Punto k1 = f(t, *s, sist);

  tmp.x = s->x + 0.5 * sist->dt * k1.x;
  tmp.v = s->v + 0.5 * sist->dt * k1.v;

  Punto k2 = f(t + 0.5 * sist->dt, tmp, sist);
  
  tmp.x	= s->x + 0.5 * sist->dt	* k2.x;
  tmp.v	= s->v + 0.5 * sist->dt	* k2.v;

  Punto k3 = f(t + 0.5 * sist->dt, tmp, sist);
			       
  tmp.x = s->x + 0.5 * sist->dt * k3.x;
  tmp.v = s->v + 0.5 * sist->dt * k3.v;

  Punto k4 = f(t * sist->dt, tmp, sist);

  s->x = s->x + (sist->dt / 6.0) * (k1.x + 2.0 * k2.x + 2.0 * k3.x + k4.x);
  s->x = s->v +(sist->dt / 6.0) * (k1.v + 2.0 * k2.v + 2.0 * k3.v + k4.v);

}

int main(int argc, char* argv[]) {
  if(argc != 9) {
    fprintf(stderr, "Errore: %s Parametri errati\n", argv[0]);
    return 1;
  }
  Punto s;
  Sistema sist;
  
  int ND = atoi(argv[1]);
  int nsteps = atoi(argv[2]);
  int stride = atoi(argv[3]);
  double x0 = atof(argv[4]);
  double v0 = atof(argv[5]);
  sist.gamma  = atof(argv[6]);
  sist.f = atof(argv[7]);
  sist.Omega = atof(argv[8]);

  if (ND <= 0 || nsteps <= 0 || stride <= 0 || sist.gamma < 0.0 || sist.Omega < 0.0) {
    fprintf(stderr, "Errore: questi valori devono essere positivi\n");
    return 1;
  }
  //Condizioni iniziali e formule matematiche che servono prima di impostare il ciclo
  double TD = 2 * PI / sist.Omega;

  sist.dt = TD / ND;

  //Stampa prima del ciclo (oppure fallo alla dine fuori dal ciclo)
  double t = 0.0;
  s.x = 0.0;
  s.v = 0.0;
  
  printf("%.10f %.10f %.10f %.10f\n", t, s.x, s.v, Energia (s, &sist));

  //Ciclo fino al passo finale
  for (int n = 1; n <= nsteps; n++) {
    double t = (n - 1) * sist.dt;
    rk4(t, &s, &sist, oscillatore);

    //Passo finale
    if (n % stride == 0) {
      double t = n * sist.dt;
      printf("%.10f %.10f %.10f %.10f\n", t, s.x, s.v, Energia (s, &sist));
    }
  }
  return 0;

}
      
