/* SPDX-License-Identifier: MIT */
/*
 * Diving Algorithm.
 *
 * Copyright (C) 2023, Joachim Klahr.
 * Author: Joachim Klahr <joachim@unix-like.se>
 */

#ifndef __DA_TISSUE_H__
#define __DA_TISSUE_H__

#ifdef __cplusplus
extern "C" {
#endif

struct tissue
{
	double nitrogen;
	double helium;
	double nitrogen_half_time;
	double nitrogen_a;
	double nitrogen_b;
	double helium_half_time;
	double helium_a;
	double helium_b;
};

#ifdef __cplusplus
}
#endif

#endif
