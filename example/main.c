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

	return 0;
}
