-- matg06.lua
-- When a player enters the area, takes away groups 1, 3, 5 and 11, shuts door 5 the first time (flag 142) and starts
-- group 8 until it is beaten. Above the lowest difficulty, after the right offering (flag 121), it also shuts door 9
-- once and, if group 8 is beaten, brings group 13.
if be:MATisPlayer() == 1 then
    -- These groups are started by other areas. Their living enemies vanish and count as still to come. The reason is
    -- not stated.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    -- Flag 142: door 5 has been shut here once. start.lua then leaves it shut when the stage is entered again.
    if be:FLGisOn(142) ~= 1 then
        be:sd("MODELCTRL", "g_d3door", 5, "SQ_SWOF")
        be:sd("HITLANDMODEL", "doorwall06", 0, "ONHIT")
        be:FLGset(142, 1)
    end
    -- Flag 129: group 8 is beaten; gene08.lua sets it and opens door 4. Which enemies are in the group is not known
    -- here.
    if be:FLGisOn(129) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
end
if be:SYSgetDifficulty() > 0 then
    if be:MATisPlayer() == 1 then
        -- Only on the way back, after the right offering (flag 121), and until group 13 is beaten (flag 134).
        if be:FLGisOn(121) == 1 and be:FLGisOn(134) ~= 1 then
            -- Group 13 comes only when group 8 is already beaten (flag 129).
            if be:FLGisOn(129) == 1 then
                be:sd("GENERATER", nil, -1, "START", "GENE-13", 1)
            end
            -- Door 9 is shut once (flag 144) and opens again when group 13 is beaten (gene13.lua).
            if be:FLGisOn(144) ~= 1 then
                be:sd("MODELCTRL", "g_d3door", 9, "SQ_SWOF")
                be:sd("HITLANDMODEL", "doorwall10", 0, "ONHIT")
                be:FLGset(144, 1)
            end
        end
    else
        -- Nobody is in the area any more: group 13 makes no more enemies, those already there stay.
        be:sd("GENERATER", nil, -1, "STOP", "GENE-13", 1)
    end
end
