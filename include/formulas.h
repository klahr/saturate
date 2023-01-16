#ifndef __DA_FORMULAS_H__
#define __DA_FORMULAS_H__

struct tissue;
struct tissue_model;

double da_get_pressure_at_altitude(double altitude);
double da_get_inert_gas_pressure(struct tissue* t, double pressure_at_depth, double initial_inert_gas_partial_pressure, double descent_rate, double time_interval);
double da_get_pressure_at_depth(double depth, double water_density);
double da_get_depth_at_pressure(double pressure, double water_density);
double da_get_depth_of_ascent_ceiling_of_tissue(struct tissue* t, double gradient_factor);
double da_get_depth_of_ascent_ceiling(struct tissue_model* tm, double gradient_factor);
double da_get_gas_pressure_left_in_tank(double depth, double tank_size, double tank_pressure, double sac_rate, double water_density, double time_interval);
double da_get_first_decompression_stop_depth(struct tissue_model* tm, double gradient_factor);

#endif
