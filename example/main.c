#include <stdio.h>
#include <formulas.h>
#include <tissue_model.h>
#include <constants.h>
#include <math.h>

int main() {
	struct tissue_model tm;
	da_init_tissue_model(&tm, 0);

	printf("    0 m: %f\n", da_get_pressure(0.0));
	printf(" 1000 m: %f\n", da_get_pressure(1000.0));
	printf("10000 m: %f\n", da_get_pressure(10000.0));

	// Start at surface.
	double P = da_get_inert_gas_pressure(&tm.compartments[0], 1.0, 2.0, 1.5);
	tm.compartments[0].nitrogen = P;

	// Descend to 30 meters.
	P = da_get_inert_gas_pressure(&tm.compartments[0], 4.0, 0.0, 20.0);
	tm.compartments[0].nitrogen = P;

	// Ascend to 10 meters.
	P = da_get_inert_gas_pressure(&tm.compartments[0], 4.0, -1.0, 2.0);
	printf("P: %f\n", P);
	return 0;
}
