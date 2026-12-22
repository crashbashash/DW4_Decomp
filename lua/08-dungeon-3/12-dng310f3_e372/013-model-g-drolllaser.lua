-- matt03.lua
-- Makes rolling laser 0 fire when a player enters its area and powers it off when nobody is left there. A variable
-- keeps it from being started again while it is already on.
if be:MATisPlayer() == 1 then
    if g_rolllaser01 ~= 1 then
        be:sd("MODELCTRL", "g_drolllaser", 0, "SQ_FIRE")
        g_rolllaser01 = 1
    end
else
    be:sd("MODELCTRL", "g_drolllaser", 0, "SQ_POWEROF")
    g_rolllaser01 = 0
end
