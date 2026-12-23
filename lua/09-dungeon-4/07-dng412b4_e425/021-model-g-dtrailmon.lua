-- tr1_r_drail02.lua
-- Called by the run and scene sequences of the rail r_drail02 with R0 or R1 in their name: stops the Trailmon with
-- the same copy number as the rail (call name 'stp') or starts its movement sequence ('sta'). The sequences with R2,
-- those of the second line, call tr2_r_drail02.lua instead, which always means Trailmon 1.
local ramNo = be:MDLgetRamNo()
-- 'stp' comes from the runs SQ_R1MOVE1 to SQ_R1MOVE3, which also call 'sta', and from some of the scene sequences
-- SQ_R1DEM.
if be:MDLisCallName("stp") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", ramNo, "SQ_STOP")
elseif be:MDLisCallName("sta") == 1 then
    -- The Trailmon's movement sequence, which also ends the effect x_dtrailmon. How it differs from SQ_B3TRIL01 is
    -- not known.
    be:sd("MODELCTRL", "g_dtrailmon", ramNo, "SQ_B4TRIL01")
end
