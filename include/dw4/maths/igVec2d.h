#ifndef DW4_MATHS_IGVEC2D_H
#define DW4_MATHS_IGVEC2D_H

/* Alchemy's two-double vector. */
struct igVec2d {
    double x;
    double y;

    igVec2d(double x_, double y_) {
        x = x_;
        y = y_;
    }
};

#endif
