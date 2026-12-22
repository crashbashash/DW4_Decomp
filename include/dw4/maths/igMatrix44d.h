#ifndef DW4_MATHS_IGMATRIX44D_H
#define DW4_MATHS_IGMATRIX44D_H

#include <string.h>
#include "dw4/maths/igVec4d.h"

/* Alchemy's 4x4 double matrix: identity by default, or copied from four rows (Alchemy 5.0 kit, igMath/igMatrix44d.h). */
class igMatrix44d {
public:
    double mat[4][4];

    igMatrix44d &operator=(const igMatrix44d &matrix);
    igMatrix44d() { makeIdentity(); }
    igMatrix44d(const igVec4d &row1, const igVec4d &row2, const igVec4d &row3, const igVec4d &row4) {
        set(row1, row2, row3, row4);
    }
    void set(const igVec4d &row1, const igVec4d &row2, const igVec4d &row3, const igVec4d &row4) {
        memcpy(&mat[0][0], &row1, sizeof(igVec4d));
        memcpy(&mat[1][0], &row2, sizeof(igVec4d));
        memcpy(&mat[2][0], &row3, sizeof(igVec4d));
        memcpy(&mat[3][0], &row4, sizeof(igVec4d));
    }
    void makeIdentity();

private:
    static void copyMatrix(double *dest, const double *source);
};

#endif
