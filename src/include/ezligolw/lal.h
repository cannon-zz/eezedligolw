/*
 * Copyright (C) 2026  Kipp Cannon
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General
 * Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
 */


#ifndef _LIBEZLIGOLW_LAL_H_
#define _LIBEZLIGOLW_LAL_H_

#include <lal/LALDict.h>
#include <lal/FrequencySeries.h>
#include <ezligolw/ezligolw.h>

#ifdef __cplusplus
extern "C" {
#endif


int ligolw_lal_table_unpack_row(struct ligolw_table *, struct ligolw_table_row, struct ligolw_unpacking_spec *);


int ligolw_sim_burst_row_callback(struct ligolw_table *, struct ligolw_table_row *, void *);
int ligolw_sim_inspiral_row_callback(struct ligolw_table *, struct ligolw_table_row *, void *);
int ligolw_sngl_burst_row_callback(struct ligolw_table *, struct ligolw_table_row *, void *);
int ligolw_sngl_inspiral_row_callback(struct ligolw_table *, struct ligolw_table_row *, void *);
int ligolw_time_slide_row_callback(struct ligolw_table *, struct ligolw_table_row *, void *);

void *ligolw_lal_table_get(ezxml_t, const char *, int (struct ligolw_table *, struct ligolw_table_row *, void *));


REAL4FrequencySeries *ligolw_REAL4FrequencySeries_parse(ezxml_t);
REAL8FrequencySeries *ligolw_REAL8FrequencySeries_parse(ezxml_t);
COMPLEX8FrequencySeries *ligolw_COMPLEX8FrequencySeries_parse(ezxml_t);
COMPLEX16FrequencySeries *ligolw_COMPLEX16FrequencySeries_parse(ezxml_t);

REAL4TimeSeries *ligolw_REAL4TimeSeries_parse(ezxml_t);
REAL8TimeSeries *ligolw_REAL8TimeSeries_parse(ezxml_t);
COMPLEX8TimeSeries *ligolw_COMPLEX8TimeSeries_parse(ezxml_t);
COMPLEX16TimeSeries *ligolw_COMPLEX16TimeSeries_parse(ezxml_t);


LALDict *ligolw_PSDs(ezxml_t);
LALDict *ligolw_PSDsFromFile(const char *);


#ifdef __cplusplus
}
#endif

#endif	/* _LIBEZLIGOLW_LAL_H_ */
