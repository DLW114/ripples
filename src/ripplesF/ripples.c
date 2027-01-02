#include "rH.h"
#include <math.h>
#include <stddef.h>

double deX = 10;
double roffset = 0;

double distence(double *p1, double *p2) {
    double dx = p2[0] - p1[0];
    double dy = p2[1] - p1[1];
    return sqrt(dx * dx + dy * dy);
}

double r_func(double *np) {
    double o[2] = {window_w / 2.0, window_h / 2.0};
    double dx = distence(o, np) / deX;
    return cos(dx + roffset);
}
