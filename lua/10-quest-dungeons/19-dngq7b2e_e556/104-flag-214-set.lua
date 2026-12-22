-- gbox27.lua
-- When box group 27 is finished, sets flag 214 and raises the quest number on the screen (counter 3) by 1, or by 2 on
-- difficulty 2. Enemy groups 13, 14 and 15 are taken away, living ones too, and group 18 comes.
be:FLGset(214, 1)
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
be:sd("GENERATER", nil, -1, "START", "GENE-18", 1)
