-- gbox26.lua
-- When box group 26 is finished, adds 1 (2 on very hard) to the quest's points, counter 3, which decide how many box
-- groups come after the boss Tonogeko is beaten. Enemy groups 13, 14 and 15, called by box groups 22, 23 and 24, are
-- taken away and group 17 comes. Sets flag 213: start.lua places this box only while it is off.
be:FLGset(213, 1)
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
-- Groups 13 to 15 stop and their living enemies vanish; these count as still to come.
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
-- Group 17 comes one frame later. Its end only sets flag 182 and opens no door.
be:sd("GENERATER", nil, -1, "START", "GENE-17", 1)
