void igMatrix44d::makeIdentity() {
    mat[0][0] = 1.0;
    mat[0][1] = 0.0;
    mat[0][2] = 0.0;
    mat[0][3] = 0.0;
    mat[1][0] = 0.0;
    mat[1][1] = 1.0;
    mat[1][2] = 0.0;
    mat[1][3] = 0.0;
    mat[2][0] = 0.0;
    mat[2][1] = 0.0;
    mat[2][2] = 1.0;
    mat[2][3] = 0.0;
    mat[3][0] = 0.0;
    mat[3][1] = 0.0;
    mat[3][2] = 0.0;
    mat[3][3] = 1.0;
}

void igMatrix44d::copyMatrix(double *dest, const double *source) {
    dest[0] = source[0];
    dest[1] = source[1];
    dest[2] = source[2];
    dest[3] = source[3];
    dest[4] = source[4];
    dest[5] = source[5];
    dest[6] = source[6];
    dest[7] = source[7];
    dest[8] = source[8];
    dest[9] = source[9];
    dest[10] = source[10];
    dest[11] = source[11];
    dest[12] = source[12];
    dest[13] = source[13];
    dest[14] = source[14];
    dest[15] = source[15];
}

igMatrix44d &igMatrix44d::operator=(const igMatrix44d &matrix) {
    if (&matrix != this)
        copyMatrix((double *)mat, (const double *)matrix.mat);
    return *this;
}
