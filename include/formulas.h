#ifndef __DA_FORMULAS_H__
#define __DA_FORMULAS_H__

struct tissue;

double da_get_pressure(double height_above_sea_level);
double da_get_inert_gas_pressure(struct tissue* t, double depth, double descent_rate, double time_interval);

#endif
