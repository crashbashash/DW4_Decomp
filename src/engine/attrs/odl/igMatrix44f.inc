void igMatrix44f::set(const igVec4f &row1, const igVec4f &row2, const igVec4f &row3, const igVec4f &row4) {
    m[0] = row1[0];
    m[1] = row1[1];
    m[2] = row1[2];
    m[3] = row1[3];
    m[4] = row2[0];
    m[5] = row2[1];
    m[6] = row2[2];
    m[7] = row2[3];
    m[8] = row3[0];
    m[9] = row3[1];
    m[10] = row3[2];
    m[11] = row3[3];
    m[12] = row4[0];
    m[13] = row4[1];
    m[14] = row4[2];
    m[15] = row4[3];
}
