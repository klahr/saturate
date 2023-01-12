#ifndef __DA_TISSUE_MODEL_H__
#define __DA_TISSUE_MODEL_H__

#include <tissue.h>

struct tissue_model
{
	struct tissue compartments[16];
};

void da_init_tissue_model(struct tissue_model* tm, double height_above_sea_level);

#endif
