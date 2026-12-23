-- tr2_r_drail02.lua
-- Called by the sequences of the second Trailmon line, those of the rail r_drail02 with R2 in their name: stops
-- Trailmon 1 (call name 'stp') or starts its movement sequence (call name 'sta'), in ordinary station runs as well as
-- in rides. Trailmon 1 is always the one of this line.
if be:MDLisCallName("stp") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", 1, "SQ_STOP")
elseif be:MDLisCallName("sta") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", 1, "SQ_B4TRIL01")
end
