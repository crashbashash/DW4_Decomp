-- matg14.lua
-- With a player in the area, takes away enemy groups 8, 9 and 11 to 13, and starts group 14 if both buttons were hit
-- (flags 204 and 205) and flag 188 does not show it finished. Safety wall 2 can be passed only while all players are
-- in the area.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-12")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
end
if be:FLGisOn(204) + be:FLGisOn(205) == 2 then
    if be:MATisPlayer() == 1 then
        if be:FLGisOn(188) ~= 1 then
            be:sd("GENERATER", nil, -1, "START", "GENE-14", 1)
        end
    else
        be:sd("GENERATER", nil, -1, "STOP", "GENE-14", 1)
    end
end
if be:MATisAllPlayer() == 1 then
    be:sd("HITLANDMODEL", "safewall2", 0, "OFFHIT")
else
    be:sd("HITLANDMODEL", "safewall2", 0, "ONHIT")
end
