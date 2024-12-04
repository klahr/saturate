/* SPDX-License-Identifier: MIT */
/*
 * Saturate
 *
 * Copyright (C) 2024, Joachim Klahr.
 * Author: Joachim Klahr <joachim@r8.rs>
 */

#include <saturate/formulas.h>
#include <saturate/tissue.h>
#include <saturate/tissue_model.h>
#include <saturate/constants.h>

#include <math.h>

double Saturate_GetPressureAtAltitude(double altitude) {
	return STP * pow(1.0 - 0.0000225577 * altitude, 5.25588) * 0.00001;
}

double Saturate_GetInertGasPressure(struct tissue* t, double pressure_at_depth, double initial_inert_gas_partial_pressure, double descent_rate, double time_interval) {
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

double Saturate_GetPressureAtDepth(double depth, double water_density) {
	return Saturate_GetPressureAtAltitude(0.0) + (water_density * STANDARD_GRAVITY * depth * 0.00001);
}

double Saturate_GetDepthAtPressure(double pressure, double water_density) {
	return (pressure - Saturate_GetPressureAtAltitude(0.0)) / (water_density * STANDARD_GRAVITY * 0.00001);
}

double Saturate_GetDepthOfAscentCeilingOfTissue(struct tissue* t, double gradient_factor) {
	const double P = t->nitrogen + t->helium;
	const double A = (t->nitrogen * t->nitrogen_a + t->helium * t->helium_a) / P;
	const double B = (t->nitrogen * t->nitrogen_b + t->helium * t->helium_b) / P;

	return (P - A * gradient_factor) / (gradient_factor / B + 1.0 - gradient_factor);
}

double Saturate_GetDepthOfAscentCeiling(struct tissue_model* tm, double gradient_factor) {
	double ceiling = 0.0;
	for (int i = 0; i < 16; ++i) {
		const double c = Saturate_GetDepthOfAscentCeilingOfTissue(&tm->compartments[i], gradient_factor);
		if (c > ceiling) {
			ceiling = c;
		}
	}

	return ceiling;
}

double Saturate_GetGasPressureLeftInTank(double depth, double tank_size, double tank_pressure, double sac_rate, double water_density, double time_interval) {
	const double pressure = Saturate_GetPressureAtDepth(depth, water_density);
	const double tank_gas_liters = tank_size * tank_pressure;
	const double liters_consumed = time_interval * sac_rate * pressure;
	const double left_in_tank = tank_gas_liters - liters_consumed;

	return left_in_tank / tank_size;
}

double Saturate_GetFirstDecompressionStopDepth(struct tissue_model* tm, double gradient_factor) {
	const double ceiling = Saturate_GetDepthOfAscentCeiling(tm, gradient_factor);
	if (ceiling > 0.0) {
		return ceil(ceiling / 3.0) * 3.0;
	}
	return 3.0;
}
