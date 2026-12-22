-- tr1_r_drail02.lua
-- Called by a sequence of the rail model r_drail02: stops the Trailmon with the same copy number as the rail (call
-- name 'stp') or starts its movement sequence (call name 'sta').
local ramNo = be:MDLgetRamNo()
if be:MDLisCallName("stp") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", ramNo, "SQ_STOP")
elseif be:MDLisCallName("sta") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", ramNo, "SQ_B4TRIL01")
end
