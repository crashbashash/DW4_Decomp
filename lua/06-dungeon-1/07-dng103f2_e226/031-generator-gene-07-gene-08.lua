-- matg05.lua
-- When a player enters this area, takes away enemy groups 5 and 10 and starts groups 7 and 8 unless already finished
-- (flags 129 and 130); group 8 also needs the script variable g_matg06 to be 1. With nobody inside, both groups send
-- no more enemies.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-05")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    if be:FLGisOn(129) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-07", 1)
    end
    if be:FLGisOn(130) ~= 1 and g_matg06 == 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-08", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-07", 1)
    be:sd("GENERATER", nil, -1, "STOP", "GENE-08", 1)
end
