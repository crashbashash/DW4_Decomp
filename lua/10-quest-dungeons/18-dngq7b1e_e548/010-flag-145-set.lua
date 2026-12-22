-- gbox32.lua
-- When box group 32 is finished, sets flag 145, adds 5 to counter 3 and shows the new total in the quest number on
-- the screen. On difficulty 2 it also starts enemy group 14.
be:FLGset(145, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
if be:SYSgetDifficulty() == 2 then
    be:sd("GENERATER", nil, -1, "START", "GENE-14")
end
