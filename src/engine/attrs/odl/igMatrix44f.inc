void igMatrix44f::set(const igVec4f &row1, const igVec4f &row2, const igVec4f &row3, const igVec4f &row4) {
    mat[0][0] = row1[0];
    mat[0][1] = row1[1];
    mat[0][2] = row1[2];
    mat[0][3] = row1[3];
    mat[1][0] = row2[0];
    mat[1][1] = row2[1];
    mat[1][2] = row2[2];
    mat[1][3] = row2[3];
    mat[2][0] = row3[0];
    mat[2][1] = row3[1];
    mat[2][2] = row3[2];
    mat[2][3] = row3[3];
    mat[3][0] = row4[0];
    mat[3][1] = row4[1];
    mat[3][2] = row4[2];
    mat[3][3] = row4[3];
}
