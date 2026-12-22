-- matg07.lua
-- With a player in the area, takes away enemy groups 5, 6, 8, 9 and 13 and starts group 7 unless flag 181 shows it
-- finished; with nobody there, no more come. The invisible safety wall 1 can be passed only while all players are in
-- the area.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-06")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
    if be:FLGisOn(181) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
end
if be:MATisAllPlayer() == 1 then
    be:sd("HITLANDMODEL", "safewall1", 0, "OFFHIT")
else
    be:sd("HITLANDMODEL", "safewall1", 0, "ONHIT")
end
