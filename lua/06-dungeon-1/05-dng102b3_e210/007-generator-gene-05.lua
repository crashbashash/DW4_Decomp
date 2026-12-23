-- matg05.lua
-- Runs when a player enters or leaves the area of enemy group 5. While somebody is in it, takes groups 7, 8 and 9
-- away, removes the flat lids (g_dcap 8 to 10) that hide the room behind breakable wall 1, and starts group 5 unless
-- flag 143 shows that it was already finished.
if be:MATisPlayer() == 1 then
    -- Takes the living enemies of these groups away and counts them as still to come. Why is not stated in the
    -- scripts.
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    local local_0
    -- These lids also go when breakable wall 1 is destroyed. SQ_DDMG makes them break up and vanish.
    for ramNo = 8, 10 do
        be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
    end
    -- Flag 143 is set when enemy group 5 is finished, so that it does not come again.
    if be:FLGisOn(143) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
end
