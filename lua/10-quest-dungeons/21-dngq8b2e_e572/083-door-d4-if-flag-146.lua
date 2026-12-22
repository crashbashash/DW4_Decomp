-- matg03.lua
-- While a player is in the area and flag 146 (set when enemy group 3 is finished) is off, switches door 1 off, makes
-- its invisible wall solid and starts group 3. When nobody is left in the area, no more of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(146) ~= 1 then
        be:sd("MODELCTRL", "g_d4door", 1, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall02", 0, "ONHIT")
        be:sd("GENERATER", nil, -1, "START", "GENE-03")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-03")
end
