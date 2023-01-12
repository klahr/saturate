#include <formulas.h>
#include <tissue.h>
#include <math.h>
#include <constants.h>

double da_get_pressure(double height_above_sea_level) {
	return STP * pow(1.0 - 0.0000225577 * height_above_sea_level, 5.25588) * 0.00001;
}

// TODO: Fix.
double da_get_inert_gas_pressure(struct tissue* t, double depth, double descent_rate, double time_interval) {
	/*const double P0 = t->nitrogen;
	const double fN2 = 0.79; // TODO: Might change.
	const double Pi0 = (depth - WATER_VAPOR_PRESSURE) * fN2;
	const double R = descent_rate * fN2;
	const double k = log(2.0) / t->nitrogen_half_time;
	const double Pn = Pi0 + R*(time_interval - (1.0/k)) - (Pi0 - P0 - (R / k)) * pow(EULERS_NUMBER, -k*time_interval);

	// TODO: Do also for helium.

	return Pn;
	*/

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
