-- matg03.lua
-- Starts enemy group 3 and sets off pharaoh coffin 0 when a player enters the area, unless flag 122 is set; that flag
-- is set when group 3 is finished.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(122) ~= 1 then
        be:sd("MODELCTRL", "g_dpharocoffin", 0, "SQ_FIRE")
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    end
    be:MATsetRun(0)
end
