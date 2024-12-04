/* SPDX-License-Identifier: MIT */
/*
 * Saturate
 *
 * Copyright (C) 2024, Joachim Klahr.
 * Author: Joachim Klahr <joachim@r8.rs>
 */

#ifndef __SATURATE_FORMULAS_H__
#define __SATURATE_FORMULAS_H__

#ifdef __cplusplus
extern "C" {
#endif

struct tissue;
struct tissue_model;

/*
 * Returns the pressure (bar) at the specified height above water (altitude).
 */
double Saturate_GetPressureAtAltitude(double altitude);

/*
 * Implementation of the Schreiner Equation and returns the pressure for a specific tissue.
 */
double Saturate_GetInertGasPressure(struct tissue* t, double pressure_at_depth, double initial_inert_gas_partial_pressure, double descent_rate, double time_interval);

/*
 * Return the pressure (bar) at a specific depth (m) and water density (kg/m3).
 */
double Saturate_GetPressureAtDepth(double depth, double water_density);

/*
 * Return the depth (m) at a specific pressure (bar) and water density (kg/m3).
 */
double Saturate_GetDepthAtPressure(double pressure, double water_density);

/*
 * Returns the ascent ceiling (m) of a specific tissue.
 * A good gradient_factor could be 0.3.
 */
double Saturate_GetDepthOfAscentCeilingOfTissue(struct tissue* t, double gradient_factor);

/*
 * Returns the ascent ceiling (m) of a specific tissue model.
 * A good gradient_factor could be 0.3.
 */
double Saturate_GetDepthOfAscentCeiling(struct tissue_model* tm, double gradient_factor);

/*
 * Returns the tank pressure (bar) left in the tank after a time interval (min) with a specific SAC rate (L/m).
 */
double Saturate_GetGasPressureLeftInTank(double depth, double tank_size, double tank_pressure, double sac_rate, double water_density, double time_interval);

/*
 * Returns the depth (m) of the first decompression stop that must be stopped at (..., 12, 9, 6, 3).
 */
double Saturate_GetFirstDecompressionStopDepth(struct tissue_model* tm, double gradient_factor);

#ifdef __cplusplus
}
#endif

#endif
