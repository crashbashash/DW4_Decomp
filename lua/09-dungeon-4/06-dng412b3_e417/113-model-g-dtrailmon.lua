-- tr3_r_drail01.lua
-- Called by a sequence of the rail model: makes Trailmon 2 (counted from 0) stop on the call 'stp' and play its
-- moving sequence on the call 'sta'.
if be:MDLisCallName("stp") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", 2, "SQ_STOP")
elseif be:MDLisCallName("sta") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", 2, "SQ_B3TRIL01")
end
