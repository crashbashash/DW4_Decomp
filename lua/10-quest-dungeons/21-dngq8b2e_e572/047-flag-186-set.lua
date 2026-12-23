-- matg09.lua
-- When a player enters the area, takes enemy groups 7, 10 and 11 away and starts group 9, unless flag 152 shows that
-- it is finished. The first time, it also removes the g_dcap objects that hide the space behind the breakable walls.
-- When nobody is in the area any more, no more of group 9 come.
if be:MATisPlayer() == 1 then
    local local_0
    -- Flag 186: the g_dcap objects here are already gone. start.lua puts them out only while it is off, and
    -- ded_g_d4bkwall.lua removes them only while it is off.
    if be:FLGisOn(186) ~= 1 then
        be:FLGset(186, 1)
        -- Flag 178: one of the breakable walls is destroyed, and its g_dcap objects 8 to 12 went with it. If it still
        -- stands, they are taken away now by SQ_DDMG.
        if be:FLGisOn(178) ~= 1 then
            for ramNo = 8, 12 do
                be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
            end
        end
        -- Flag 179: the same for another breakable wall and the g_dcap objects 13 to 18.
        if be:FLGisOn(179) ~= 1 then
            for ramNo = 13, 18 do
                be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
            end
        end
    end
    -- STOPREVERS takes the living enemies of these groups away and counts them as still to come.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    -- Flag 152 is set by gene09.lua when group 9 is finished, so that it does not come again.
    if be:FLGisOn(152) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-09", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-09", 1)
end
