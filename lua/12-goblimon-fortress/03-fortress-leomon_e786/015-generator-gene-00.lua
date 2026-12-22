-- matg00.lua
-- Starts enemy group 0 when a player is in the area, while flags 383 and 20 (Leomon is free, Goblin Fortress is done)
-- are off. The once-only check reads IFLG01 but the script sets g_IFLG01, so it does not prevent a second start.
if be:FLGisOn(383) == 0 and be:FLGisOn(20) == 0 and IFLG01 ~= 1 and be:MATisPlayer() == 1 then
    be:sd("MODELCTRL", "n_leomon", 0, "SQ_DEMOWAIT")
    be:sd("GENERATER", nil, -1, "START", "GENE-00")
    g_IFLG01 = 1
else
end
