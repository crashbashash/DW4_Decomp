#ifndef DW4_BEDATABASE_H
#define DW4_BEDATABASE_H

#include "dw4/support/gap_classes.h"

/* A beDataBase is a table of records (rows). Its cells are split by type into six data lists (char,
 * short, int, float, bool, string); each data list is paired with an "offset list" that names the
 * table's columns for that type. A cell of record R and column C is stored row-major at index
 * (columnCount * R + C) of the matching data list. The record getters look a cell up by column name. */


#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
}
#endif

#endif
