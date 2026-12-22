-- wht_e_mammos.lua
-- Called by a sequence of the boss Mammos: makes him go on to his attack sequence SQ_ATCK3 and shakes the camera.
be:MDLsetSeq("SQ_ATCK3")
be:sd("CAMERA", nil, -1, "SHAKE", "37/F<0.3>/F<3.0>/F<60.0>")
