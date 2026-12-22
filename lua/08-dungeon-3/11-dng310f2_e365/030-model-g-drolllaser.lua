-- matt02.lua
-- Makes the rolling laser fire when a player enters its area and powers it off when nobody is left there. A global
-- remembers that it is already firing, so that it is not started again.
if be:MATisPlayer() == 1 then
    if g_rolllaser01 ~= 1 then
        be:sd("MODELCTRL", "g_drolllaser", 0, "SQ_FIRE")
        g_rolllaser01 = 1
    end
else
    be:sd("MODELCTRL", "g_drolllaser", 0, "SQ_POWEROF")
    g_rolllaser01 = 0
end
