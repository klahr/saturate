#include <stdio.h>
#include <formulas.h>
#include <tissue_model.h>
#include <constants.h>
#include <math.h>
#include <unistd.h>

// https://wrobell.dcmod.org/decotengu/model.html

struct dive
{
	double duration;
	struct tissue_model body;
	double water_density;
	double nitrogen_pressure;
	double helium_pressure;
	double tank_size;
	double tank_pressure;
	double depth;
	double descent_rate;
};

void init_dive(struct dive* d) {
	d->duration = 0.0;
	d->water_density = SALT_WATER_DENSITY;
	d->nitrogen_pressure = 0.79;
	d->helium_pressure = 0.0;
	d->tank_size = 10.0;
	d->tank_pressure = 200.0;
	d->depth = 0.0;
	d->descent_rate = 0.0;
	da_init_tissue_model(&d->body, 0.0);
}

void exec_dive(struct dive* d, const char* instructions[], int number_of_instructions) {
	int duration = 0;
	int current_instruction = 0;
	struct
	{
		int time;
		char action;
		double a;
		double b;
		double c;
	}line;

	while (1) {
		if (current_instruction >= number_of_instructions) {
			break;
		}

		sscanf(instructions[current_instruction], "%d %c %lf %lf %lf", &line.time, &line.action, &line.a, &line.b, &line.c);
		if (line.time < duration) {
			printf("doing: %s\n", instructions[current_instruction]);
			if (line.action == 'd') {
				d->descent_rate = line.a;
			}
			fflush(stdout);
			++current_instruction;
		}

		d->depth += d->descent_rate / 60.0;
		if (d->depth < 0.0) {
			d->depth = 0.0;
			d->descent_rate = 0.0;
		}

		for (int i = 0; i < 16; ++i) {
			double P = da_get_inert_gas_pressure(&d->body.compartments[i], da_get_pressure_at_depth(d->depth, d->water_density), 0.68, d->descent_rate / 10.0, 1.0 / 60.0);
			d->body.compartments[i].nitrogen = P;
		}

		++duration;
		printf("%d: c(0) %.2lf depth: %.2lf cealing: %.2lf stop at: %.0lf\n", duration, d->body.compartments[0].nitrogen, d->depth, da_get_depth_of_ascent_ceiling(&d->body, 0.3), da_get_first_decompression_stop_depth(&d->body, 0.3));
		fflush(stdout);
		usleep(0.005 * 1000000);
	}
}

int main() {
	struct dive d;
	init_dive(&d);
	const char* instructions[5];
	instructions[0] = "0 d 0";
	instructions[1] = "60 d 20";
	instructions[2] = "150 d 0";
	instructions[3] = "1350 d -10";
	instructions[4] = "1530 d 0";

	exec_dive(&d, instructions, sizeof(instructions) / sizeof(const char*));

	init_dive(&d);
	const double gf = 0.3;

	// Start at surface.
	for (int i = 0; i < 16; ++i) {
		double P = da_get_inert_gas_pressure(&d.body.compartments[i], 1.0, 0.68, 2.0, 1.0);
		d.body.compartments[i].nitrogen = P;
	}
	printf("P(0)   : %f\n", d.body.compartments[0].nitrogen);
	printf("ceil   : %f\n", da_get_depth_of_ascent_ceiling(&d.body, gf));

	// Descend to 30 meters.
	for (int i = 0; i < 16; ++i) {
		double P = da_get_inert_gas_pressure(&d.body.compartments[i], 4.0, 0.68, 0.0, 20.0);
		d.body.compartments[i].nitrogen = P;
	}
	printf("P(0)   : %f\n", d.body.compartments[0].nitrogen);
	printf("ceil   : %f\n", da_get_depth_of_ascent_ceiling(&d.body, gf));

	// Ascend to 10 meters.
	for (int i = 0; i < 16; ++i) {
		double P = da_get_inert_gas_pressure(&d.body.compartments[i], 4.0, 0.68, -1.0, 2.0);
		d.body.compartments[i].nitrogen = P;
	}
	printf("P(0)   : %f\n", d.body.compartments[0].nitrogen);
	printf("ceil   : %f\n", da_get_depth_of_ascent_ceiling(&d.body, gf));

	return 0;
}
