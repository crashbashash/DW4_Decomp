-- tr3_r_drail01.lua
-- Called by the movement and ride sequences of rail 2 (SQ_R3MOVE.., SQ_R3DEMO..; names count from 1, copies from 0):
-- makes Trailmon 2, which belongs to that rail, stop on the call 'stp' and play its moving sequence on 'sta'. The
-- number can be fixed because only sequences named R3 call it; tr2_r_drail01.lua takes the rail's own number instead.
if be:MDLisCallName("stp") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", 2, "SQ_STOP")
elseif be:MDLisCallName("sta") == 1 then
    be:sd("MODELCTRL", "g_dtrailmon", 2, "SQ_B3TRIL01")
end
