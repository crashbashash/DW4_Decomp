-- hit_g_gatesign.lua
-- When a gate sign is hit, switches it on, opens the sand gate that belongs to it two seconds later and sets g_IFLG01
-- to 1, the value by which the train's next track is chosen.
be:MDLsetDMGTurn(0)
be:MDLsetSeq("SQ_SWON")
if be:MDLgetRamNo() == 0 then
    be:sd("MODELCTRL", "g_sandgate", 0, "SQ_SWON", 120)
    g_IFLG01 = 1
else
    be:sd("MODELCTRL", "g_sandgate", 1, "SQ_SWON", 120)
    g_IFLG01 = 1
end
