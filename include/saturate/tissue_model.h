/* SPDX-License-Identifier: MIT */
/*
 * Saturate
 *
 * Copyright (C) 2024, Joachim Klahr.
 * Author: Joachim Klahr <joachim@r8.rs>
 */

#ifndef __SATURATE_TISSUE_MODEL_H__
#define __SATURATE_TISSUE_MODEL_H__

#include <saturate/tissue.h>

#ifdef __cplusplus
extern "C" {
#endif

struct tissue_model
{
	struct tissue compartments[16];
};

void Saturate_InitTissueModel(struct tissue_model* tm, double height_above_sea_level);

#ifdef __cplusplus
}
#endif

#endif
