-- tr2_r_drail02.lua
-- Called by a sequence of the rail model r_drail02: stops Trailmon 1 (call name 'stp') or starts its movement
-- sequence (call name 'sta').
if be:MDLisCallName("stp") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", 1, "SQ_STOP")
elseif be:MDLisCallName("sta") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", 1, "SQ_B4TRIL01")
end
