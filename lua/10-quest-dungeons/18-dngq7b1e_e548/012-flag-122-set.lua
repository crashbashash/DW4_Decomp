-- gbox09.lua
-- When box group 9 is finished, adds 5 to the quest's points (counter 3) and shows the new total on the screen. On
-- difficulty 2 (very hard) it also takes enemy group 11 away, its living enemies too, and starts group 10 a frame
-- later. Sets flag 122, so that the stage's start does not put this box there again.
be:FLGset(122, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
if be:SYSgetDifficulty() == 2 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-11")
    be:sd("GENERATER", nil, -1, "START", "GENE-10", 1)
end
