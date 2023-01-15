#include <formulas.h>
#include <tissue.h>
#include <math.h>
#include <constants.h>

double da_get_pressure_at_altitude(double altitude) {
	return STP * pow(1.0 - 0.0000225577 * altitude, 5.25588) * 0.00001;
}

// TODO: Fix.
double da_get_inert_gas_pressure(struct tissue* t, double depth, double descent_rate, double time_interval) {
	// depth is supposed to be in bar, and descent_rate in bar/min.
	const double Pi = t->nitrogen;
	const double Pabs = depth;
	const double Fgas = 0.68; // TODO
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

double da_get_depth_of_ascent_ceiling(struct tissue* t, double gradient_factor) {
	const double P = t->nitrogen;
	const double A = t->nitrogen_a;
	const double B = t->nitrogen_b;

	return (P - A * gradient_factor) / (gradient_factor / B + 1.0 - gradient_factor);
}

double da_get_gas_left_in_tank(double depth, double tank_size, double tank_pressure, double sac_rate, double water_density, double time_interval) {
	const double pressure = da_get_pressure_at_depth(depth, water_density);
	const double tank_gas_liters = tank_size * tank_pressure;
	const double liters_consumed = time_interval * sac_rate * pressure;
	const double left_in_tank = tank_gas_liters - liters_consumed;

	return left_in_tank / tank_size;
}
