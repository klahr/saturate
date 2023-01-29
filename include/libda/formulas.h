/* SPDX-License-Identifier: MIT */
/*
 * Diving Algorithm.
 *
 * Copyright (C) 2023, Joachim Klahr.
 * Author: Joachim Klahr <joachim@unix-like.se>
 */

#ifndef __DA_FORMULAS_H__
#define __DA_FORMULAS_H__

#ifdef __cplusplus
extern "C" {
#endif

struct tissue;
struct tissue_model;

/*
 * Returns the pressure (bar) at the specified height above water (altitude).
 */
double da_get_pressure_at_altitude(double altitude);

/*
 * Implementation of the Schreiner Equation and returns the pressure for a specific tissue.
 */
double da_get_inert_gas_pressure(struct tissue* t, double pressure_at_depth, double initial_inert_gas_partial_pressure, double descent_rate, double time_interval);

/*
 * Return the pressure (bar) at a specific depth (m) and water density (kg/m3).
 */
double da_get_pressure_at_depth(double depth, double water_density);

/*
 * Return the depth (m) at a specific pressure (bar) and water density (kg/m3).
 */
double da_get_depth_at_pressure(double pressure, double water_density);

/*
 * Returns the ascent ceiling (m) of a specific tissue.
 * A good gradient_factor could be 0.3.
 */
double da_get_depth_of_ascent_ceiling_of_tissue(struct tissue* t, double gradient_factor);

/*
 * Returns the ascent ceiling (m) of a specific tissue model.
 * A good gradient_factor could be 0.3.
 */
double da_get_depth_of_ascent_ceiling(struct tissue_model* tm, double gradient_factor);

/*
 * Returns the tank pressure (bar) left in the tank after a time interval (min) with a specific SAC rate (L/m).
 */
double da_get_gas_pressure_left_in_tank(double depth, double tank_size, double tank_pressure, double sac_rate, double water_density, double time_interval);

/*
 * Returns the depth (m) of the first decompression stop that must be stopped at (..., 12, 9, 6, 3).
 */
double da_get_first_decompression_stop_depth(struct tissue_model* tm, double gradient_factor);

#ifdef __cplusplus
}
#endif

#endif
