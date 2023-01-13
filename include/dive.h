#ifndef __DA_DIVE_H__
#define __DA_DIVE_H__

#include <tissue_model.h>

struct dive
{
	double duration;
	struct tissue_model body;
	double water_density;
	double nitrogen_pressure;
	double helium_pressure;
};

void da_init_dive(struct dive* d);

#endif
