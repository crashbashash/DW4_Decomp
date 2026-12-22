-- gbox28.lua
-- When box group 28 is finished, sets flag 215 and raises the quest number on the screen (counter 3) by 1, or by 2 on
-- difficulty 2. Enemy groups 13 to 16 are taken away, living ones too, and group 19 comes.
be:FLGset(215, 1)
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
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-16")
be:sd("GENERATER", nil, -1, "START", "GENE-19", 1)
