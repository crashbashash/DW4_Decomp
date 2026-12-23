-- matg05.lua
-- Runs when a player enters or leaves the area of enemy group 5: takes away groups 1, 3, 8 and 9 and starts group 5,
-- unless flag 120 (group 5 finished, door 0 open) is set. The first entry also removes the g_dcap objects 0 to 11,
-- the flat lids that hide the room behind breakable wall 0. With nobody inside, no more of group 5 come.
local local_0
if be:MATisPlayer() == 1 then
    -- g_dcap (the variable) is 1 once the lids are gone; the script of the destroyed wall 0 sets it too, so they are
    -- removed only once.
    if g_dcap ~= 1 then
        for ramNo = 0, 11 do
            -- SQ_DDMG is the breaking-up sequence, after which the model vanishes: the hidden room comes into view.
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
        g_dcap = 1
    end
    -- STOPREVERS takes the living enemies away and counts them as still to come. Why these four groups is not stated.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    -- Flag 120: group 5 was finished once; its door 0 then stays open and the group does not come again.
    if be:FLGisOn(120) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    -- Nobody is in the area any more: the group makes no new enemies, those already there stay.
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
