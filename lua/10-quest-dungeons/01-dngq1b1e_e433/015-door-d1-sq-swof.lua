-- matg04.lua
-- When a player enters the area and enemy group 4 is not yet finished (flag 103 off), shuts door 2 with its invisible
-- wall, once per visit, and starts the group. When the area is left, no more enemies of the group come.
if be:MATisPlayer() == 1 then
    if be:FLGisOn(103) ~= 1 then
        if g_door03 ~= 1 then
            be:sd("MODELCTRL", "g_d1door", 2, "SQ_SWOF")
            be:sd("HITLANDMODEL", "doorwall03", 0, "ONHIT")
            g_door03 = 1
        end
        be:sd("GENERATER", nil, -1, "START", "GENE-04")
    else
        be:MATsetRun(0)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-04")
end
