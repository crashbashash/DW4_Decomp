-- matt15.lua
-- When a player is in this area, puts rail 3 into mode 3, in which Trailmon offers the ride back, and takes enemy
-- groups 18 and 20 away. Sets flag 162, which keeps the g_dcap objects from number 49 on from appearing again.
if be:MATisPlayer() == 1 then
    be:FLGset(162, 1)
    g_r04mode = 3
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-18")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-20")
end
