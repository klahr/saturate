#include <stdio.h>
#include <formulas.h>
#include <tissue_model.h>
#include <constants.h>
#include <math.h>

int main() {
	struct tissue_model tm;
	da_init_tissue_model(&tm, 0);

	printf("    0 m: %f\n", da_get_pressure_at_altitude(0.0));
	printf(" 1000 m: %f\n", da_get_pressure_at_altitude(1000.0));
	printf("10000 m: %f\n", da_get_pressure_at_altitude(10000.0));

	// Start at surface.
	double P = da_get_inert_gas_pressure(&tm.compartments[0], 1.0, 2.0, 1.5);
	tm.compartments[0].nitrogen = P;
	printf("ceiling: %f\n", da_get_depth_of_ascent_ceiling(&tm.compartments[0], 0.3));

	// Descend to 30 meters.
	P = da_get_inert_gas_pressure(&tm.compartments[0], 4.0, 0.0, 20.0);
	tm.compartments[0].nitrogen = P;
	printf("ceiling: %f\n", da_get_depth_of_ascent_ceiling(&tm.compartments[0], 0.3));

	// Ascend to 10 meters.
	P = da_get_inert_gas_pressure(&tm.compartments[0], 4.0, -1.0, 2.0);
	tm.compartments[0].nitrogen = P;
	printf("P: %f\n", P);
	printf("ceiling: %f\n", da_get_depth_of_ascent_ceiling(&tm.compartments[0], 0.3));

	printf("depth: %f\n", da_get_depth_at_pressure(da_get_depth_of_ascent_ceiling(&tm.compartments[0], 0.3), 998.0));
	printf("depth: %f\n", da_get_depth_at_pressure(2.0, 998.0));
	printf("press: %f\n", da_get_pressure_at_depth(10.0, 998.0));

	return 0;
}
