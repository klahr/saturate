/* SPDX-License-Identifier: MIT */
/*
 * Diving Algorithm.
 *
 * Copyright (C) 2023, Joachim Klahr.
 * Author: Joachim Klahr <joachim@unix-like.se>
 */

#ifndef __DA_TISSUE_MODEL_H__
#define __DA_TISSUE_MODEL_H__

#include <libda/tissue.h>

#ifdef __cplusplus
extern "C" {
#endif

struct tissue_model
{
	struct tissue compartments[16];
};

void da_init_tissue_model(struct tissue_model* tm, double height_above_sea_level);

#ifdef __cplusplus
}
#endif

#endif
