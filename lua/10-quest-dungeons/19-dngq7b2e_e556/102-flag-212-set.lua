-- gbox25.lua
-- When box group 25 is finished, sets flag 212 and adds 1 (2 on difficulty 2) to the quest's counter 3 shown on the
-- screen. Enemy groups 13, 14, 15 and 19 are stopped and their living enemies taken away; group 16 comes instead.
be:FLGset(212, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 2
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
be:sd("GENERATER", nil, -1, "START", "GENE-16", 1)
