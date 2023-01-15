#include <stdio.h>
#include <formulas.h>
#include <tissue_model.h>
#include <constants.h>
#include <dive.h>
#include <math.h>

void run() {
	struct dive d;
	da_init_dive(&d);

	printf("start of dive\n");

	char line[1024] = {0};
	char command;
	double args[4];

	int run = 1;
	while (run) {
		printf("> ");
		fgets(line, sizeof(line), stdin);
		sscanf(line, "%c %lf %lf %lf %lf", &command, &args[0], &args[1], &args[2], &args[3]);
		switch (command) {
		case 'q':
			run = 0;
			break;
		case 'd':
			// Descent
			for (int i = 0; i < 1/*16*/; ++i) {
				d.body.compartments[i].nitrogen = da_get_inert_gas_pressure(&d.body.compartments[i], args[0], args[1], args[2]);
			}
			break;
		case 'a':
			// Ascent
			break;
		case 's':
			// Stay
			break;
		case 'p':
			// Print
			break;
		default:
			printf("unknown command\n");
		}
		d.duration += 1.0;
		printf("\n");
	}
}

int main() {
	struct tissue_model tm;
	da_init_tissue_model(&tm, 0);

	printf("air left: %f\n", da_get_gas_left_in_tank(5.0, 10.0, 200.0, 15.0, FRESH_WATER_DENSITY, 60.0));

	//run();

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
