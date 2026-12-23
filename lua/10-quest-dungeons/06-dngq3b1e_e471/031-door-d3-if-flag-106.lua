-- matg07.lua
-- When a player enters the area, takes away enemy groups 2-4 and 9-11. Once all players are in and flag 106 (group 7
-- finished) is off, shuts a door for the fight and starts group 7: door 4 at first, door 5 once flag 121 is on (set
-- outside this stage; the exit then ends the visit with the closing scene). With nobody in the area, group 7 makes no
-- more enemies.
if be:MATisPlayer() == 1 then
    -- These groups belong to other areas. STOPREVERS takes their living enemies away and counts them as still to
    -- come, so they can return.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    if be:MATisAllPlayer() == 1 and be:FLGisOn(106) ~= 1 then
        if be:FLGisOn(121) ~= 1 then
            -- Flag 139: door 4 is shut for this fight. When group 7 is finished, the door opens and the flag is
            -- cleared.
            if be:FLGisOn(139) ~= 1 then
                be:sd("MODELCTRL", "g_d3door", 4, "SQ_SWOF")
                be:sd("HITLANDMODEL", "doorwall05", 0, "ONHIT")
                be:FLGset(139, 1)
            end
        -- Flag 140: the same for door 5, used once flag 121 is on.
        elseif be:FLGisOn(140) ~= 1 then
            be:sd("MODELCTRL", "g_d3door", 5, "SQ_SWOF")
            be:sd("HITLANDMODEL", "doorwall06", 0, "ONHIT")
            be:FLGset(140, 1)
        end
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
else
    -- Nobody is in the area: no more enemies come, but those already there stay.
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
end
