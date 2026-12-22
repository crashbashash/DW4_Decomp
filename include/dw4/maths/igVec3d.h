#ifndef DW4_MATHS_IGVEC3D_H
#define DW4_MATHS_IGVEC3D_H

/* Alchemy's three-double vector. */
struct igVec3d {
    double x;
    double y;
    double z;

    igVec3d(double x_, double y_, double z_) {
        x = x_;
        y = y_;
        z = z_;
    }
};

#endif
