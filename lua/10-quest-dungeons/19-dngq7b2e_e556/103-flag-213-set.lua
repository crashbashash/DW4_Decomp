-- gbox26.lua
-- When box group 26 is finished, sets flag 213 and adds 1 (2 on difficulty 2) to the quest's counter 3 shown on the
-- screen. Enemy groups 13, 14 and 15 are stopped and their living enemies taken away; group 17 comes instead.
be:FLGset(213, 1)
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
be:sd("GENERATER", nil, -1, "START", "GENE-17", 1)
