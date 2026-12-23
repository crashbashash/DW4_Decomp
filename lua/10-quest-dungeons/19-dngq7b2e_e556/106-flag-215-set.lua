-- gbox28.lua
-- When box group 28 is finished, adds 1 (2 on very hard) to the quest's points, counter 3, which decide how many box
-- groups come after the boss Tonogeko is beaten. Enemy groups 13 to 16 are taken away, living ones too, and group 19
-- comes. Sets flag 215: start.lua places this box only while it is off.
be:FLGset(215, 1)
local local_0
-- Difficulty 2 is very hard: this box is worth 2 points there instead of 1.
if be:SYSgetDifficulty() == 2 then
    local_0 = 2
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
-- questnm1 is the number display of the quest's points.
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
-- Groups 13 to 15 were called by box groups 22 to 24. They and group 16 stop, and their living enemies vanish.
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-16")
-- Group 19 comes one frame later. Its end only sets flag 184 and opens no door.
be:sd("GENERATER", nil, -1, "START", "GENE-19", 1)
