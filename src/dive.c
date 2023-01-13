#include <dive.h>

void da_init_dive(struct dive* d) {
	d->duration = 0.0;
	d->water_density = 1020.0;
	d->nitrogen_pressure = 0.79;
	d->helium_pressure = 0.0;
	da_init_tissue_model(&d->body, 0.0);
}
