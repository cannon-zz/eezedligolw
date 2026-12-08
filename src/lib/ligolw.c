/*
 * Copyright (C) 2007,2021,2022,2025,2026  Kipp Cannon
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


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <./stream.h>
#include <ezligolw/ezligolw.h>


/*
 * Extract the meaningful portion of a Name attribute.  The return value is
 * NULL if Name is NULL.  If there are no colons (":") in Name then the
 * return value is Name.  Otherwise, if there is at least one colon, and if
 * suffix is not NULL and the end of Name is not ":suffix" the return value
 * is NULL.  If the end of Name equals ":suffix" or if suffix is NULL then
 * the return value is the address of the second last colon-delimited
 * substring, i.e. the address of the start of the colon-free string
 * preceding the last colon and suffix.
 *
 * NOTE: if Name begins within a colon, the return value is the address of
 * that colon.
 */


const char *ligolw_strip_name(const char *Name, const char *suffix)
{
	/* start of Name or 2nd last ':' if more than 1 */
	const char *start = Name - 1;
	/* last ':' if at least 1 */
	const char *end = NULL;

	if(Name)
		for(; *Name; Name++) {
			if(*Name == ':') {
				if(end)
					start = end;
				end = Name;
			}
		}
	start++;

	if(end && suffix && strcmp(end + 1, suffix))
		return NULL;

	return start;
}


/*
 * search for and return the first element of the given type in the XML
 * tree rooted at the given element.  if name is not NULL, then the element
 * must have a Name attribute and it must equal the given value.
 *
 * Example:
 *
 *	for(
 *		elem = ligolw_elem_iter(root, "LIGO_LW", "REAL8FrequencySeries");
 *		elem;
 *		elem = ligolw_elem_next(elem, "LIGO_LW", "REAL8FrequencySeries")
 *	) {
 *		...
 *	}
 */


ezxml_t ligolw_elem_iter(ezxml_t elem, const char *type, const char *name)
{
	int n = name ? strlen(name) : 0;

	for(elem = ezxml_child(elem, type); elem; elem = elem->next)
		if(!name || !strncmp(ligolw_strip_name(ezxml_attr(elem, "Name"), NULL), name, n))
			break;
	return elem;
}


ezxml_t ligolw_elem_next(ezxml_t elem, const char *type, const char *name)
{
	int n = name ? strlen(name) : 0;

	for(elem = elem ? elem->next : NULL; elem; elem = elem->next)
		if(!name || !strncmp(ligolw_strip_name(ezxml_attr(elem, "Name"), NULL), name, n))
			break;
	return elem;
}
