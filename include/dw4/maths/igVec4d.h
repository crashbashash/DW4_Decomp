#ifndef DW4_MATHS_IGVEC4D_H
#define DW4_MATHS_IGVEC4D_H

/* Alchemy's four-double vector. */
struct igVec4d {
    double x;
    double y;
    double z;
    double w;

    igVec4d() {}
    igVec4d(double x_, double y_, double z_, double w_) {
        x = x_;
        y = y_;
        z = z_;
        w = w_;
    }
};

#endif
