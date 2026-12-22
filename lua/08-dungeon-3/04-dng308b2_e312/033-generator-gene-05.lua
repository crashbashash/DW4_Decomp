-- matg05.lua
-- When a player enters the area, takes away enemy groups 1, 3, 8 and 9 and starts group 5 unless flag 120 (group 5
-- finished) is set. The first time, g_dcap objects 0 to 11 also play their damage sequence. With nobody inside, no
-- more of group 5 come.
local local_0
if be:MATisPlayer() == 1 then
    if g_dcap ~= 1 then
        for ramNo = 0, 11 do
            be:sd("MODELCTRL", "g_dcap", ramNo, "SQ_DDMG")
        end
        g_dcap = 1
    end
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-01")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-03")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-08")
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-09")
    if be:FLGisOn(120) ~= 1 then
        be:sd("GENERATER", nil, -1, "START", "GENE-05", 1)
    end
else
    be:sd("GENERATER", nil, -1, "STOP", "GENE-05", 1)
end
