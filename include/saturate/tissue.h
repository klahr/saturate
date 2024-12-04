/* SPDX-License-Identifier: MIT */
/*
 * Saturate
 *
 * Copyright (C) 2024, Joachim Klahr.
 * Author: Joachim Klahr <joachim@r8.rs>
 */

#ifndef __SATURATE_TISSUE_H__
#define __SATURATE_TISSUE_H__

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
