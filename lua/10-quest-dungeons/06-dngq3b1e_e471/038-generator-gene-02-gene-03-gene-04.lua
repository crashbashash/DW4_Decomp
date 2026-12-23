-- matt01.lua
-- Runs when a player enters or leaves the area. While somebody is in it, enemy groups 2, 3, 4, 9, 10 and 11 are taken
-- away; they count as still to come, so their own areas can start them again. With flag 121 on (the way back against
-- the clock), the five damage floors are also on while somebody is here and off when nobody is.
local local_0
-- Flag 121: the way back against the clock. No script of this stage sets it.
if be:FLGisOn(121) == 1 then
    if be:MATisPlayer() == 1 then
        for i = 0, 4 do
            -- The floor's waiting sequence now begins at its label ON2. How ON2 differs from a plain ON is not known.
            be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/ON2")
        end
    else
        for i = 0, 4 do
            be:sd("MODELCTRL", "g_ddamagefloor", i, "SETLABEL", "SQ_WAIT/OFF")
        end
    end
end
-- Groups of other areas: living enemies vanish and count as still to come. Groups 9 to 11 are started only with flag
-- 121 on.
if be:MATisPlayer() == 1 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-02")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-04")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
end
