#include <tissue_model.h>
#include <constants.h>
#include <formulas.h>

void da_init_tissue_model(struct tissue_model* tm, double height_above_sea_level) {
	const double ATM = da_get_pressure_at_altitude(height_above_sea_level);

	// TODO: Should these be in seconds?
	const double nitrogen_half_times[] = {
		5.0,
		480.0,
		750.0,
		1110.0,
		1620.0,
		2300.0,
		3260.0,
		4620.0,
		6540.0,
		8760.0,
		11220.0,
		14340.0,
		18300.0,
		23400.0,
		29880.0,
		38100.0
	};

	const double helium_half_times[] = {
		// TODO https://en.wikipedia.org/wiki/B%C3%BChlmann_decompression_algorithm
	};

	for (int i = 0; i < 16; ++i) {
		tm->compartments[i].helium = 0.0;
		tm->compartments[i].nitrogen = 0.7902 * (ATM - WATER_VAPOR_PRESSURE);
		tm->compartments[i].nitrogen_half_time = nitrogen_half_times[i];
		tm->compartments[i].nitrogen_a = 1.1696;
		tm->compartments[i].nitrogen_b = 0.5578;
		//tm->compartments[i].helium_half_time = helium_half_times[i];
	}
}
