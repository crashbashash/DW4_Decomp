-- matt01.lua
-- When a player is in the area, takes away enemy groups 2, 3, 4, 9, 10 and 11. If flag 121 is on, it also switches
-- the five damage floors on while somebody is in the area and off when nobody is.
local local_0
if be:FLGisOn(121) == 1 then
    if be:MATisPlayer() == 1 then
        for i = 0, 4 do
            be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON2")
        end
    else
        for i = 0, 4 do
            be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
        end
    end
end
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
end
