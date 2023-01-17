/* SPDX-License-Identifier: MIT */
/*
 * Diving Algorithm.
 *
 * Copyright (C) 2023, Joachim Klahr.
 * Author: Joachim Klahr <joachim@unix-like.se>
 */

#include <libda/formulas.h>
#include <libda/tissue.h>
#include <libda/tissue_model.h>
#include <libda/constants.h>

#include <math.h>

double da_get_pressure_at_altitude(double altitude) {
	return STP * pow(1.0 - 0.0000225577 * altitude, 5.25588) * 0.00001;
}

double da_get_inert_gas_pressure(struct tissue* t, double pressure_at_depth, double initial_inert_gas_partial_pressure, double descent_rate, double time_interval) {
	const double Pi = t->nitrogen;
	const double Pabs = pressure_at_depth;
	const double Fgas = initial_inert_gas_partial_pressure;
	const double Palv = Fgas * (Pabs -  WATER_VAPOR_PRESSURE);
	const double Prate = descent_rate;
	const double R = Fgas * Prate;
	const double Thl = t->nitrogen_half_time;
	const double k = log(2.0) / Thl;

	return Palv + R * (time_interval - 1.0 / k) - (Palv - Pi - R / k) * pow(EULERS_NUMBER, -k * time_interval);
}

double da_get_pressure_at_depth(double depth, double water_density) {
	return da_get_pressure_at_altitude(0.0) + (water_density * STANDARD_GRAVITY * depth * 0.00001);
}

double da_get_depth_at_pressure(double pressure, double water_density) {
	return (pressure - da_get_pressure_at_altitude(0.0)) / (water_density * STANDARD_GRAVITY * 0.00001);
}

double da_get_depth_of_ascent_ceiling_of_tissue(struct tissue* t, double gradient_factor) {
	const double P = t->nitrogen + t->helium;
	const double A = (t->nitrogen * t->nitrogen_a + t->helium * t->helium_a) / P;
	const double B = (t->nitrogen * t->nitrogen_b + t->helium * t->helium_b) / P;

	return (P - A * gradient_factor) / (gradient_factor / B + 1.0 - gradient_factor);
}

double da_get_depth_of_ascent_ceiling(struct tissue_model* tm, double gradient_factor) {
	double ceiling = 0.0;
	for (int i = 0; i < 16; ++i) {
		const double c = da_get_depth_of_ascent_ceiling_of_tissue(&tm->compartments[i], gradient_factor);
		if (c > ceiling) {
			ceiling = c;
		}
	}

	return ceiling;
}

double da_get_gas_pressure_left_in_tank(double depth, double tank_size, double tank_pressure, double sac_rate, double water_density, double time_interval) {
	const double pressure = da_get_pressure_at_depth(depth, water_density);
	const double tank_gas_liters = tank_size * tank_pressure;
	const double liters_consumed = time_interval * sac_rate * pressure;
	const double left_in_tank = tank_gas_liters - liters_consumed;

	return left_in_tank / tank_size;
}

double da_get_first_decompression_stop_depth(struct tissue_model* tm, double gradient_factor) {
	const double ceiling = da_get_depth_of_ascent_ceiling(tm, gradient_factor);
	if (ceiling > 0.0) {
		return ceil(ceiling / 3.0) * 3.0;
	}
	return 3.0;
}
