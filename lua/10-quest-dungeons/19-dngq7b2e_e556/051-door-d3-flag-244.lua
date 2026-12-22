-- matg03.lua
-- When a player is in this area, takes enemy groups 6 and 7 away and starts group 3 unless flag 168 shows it was
-- finished. Once all players are in, closes door 2 behind an invisible wall, a single time, and sets flag 244 to
-- remember it.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-07")
    if be:FLGisOn(168) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-03", 1)
    end
end
if be:MATisAllPlayer() == 1 and be:FLGisOn(244) ~= 1 then
    be:sd("MODELCTRL", "g_d3door", 2, "SQ_SWOF")
    be:sd("HITLANDMODEL", "doorwall03", 0, "ONHIT")
    be:FLGset(244, 1)
end
