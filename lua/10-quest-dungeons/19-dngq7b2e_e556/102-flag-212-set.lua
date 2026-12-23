-- gbox25.lua
-- When box group 25 is finished, adds 1 (2 on very hard) to counter 3, the quest's points, which decide the box
-- groups that appear after the boss Tonogeko dies. Enemy groups 13, 14, 15 and 19 are taken away and group 16 comes
-- instead. Sets flag 212, so that start.lua does not place this box again when the stage is loaded anew.
be:FLGset(212, 1)
local local_0
-- Difficulty 2 is very hard: the group is worth 2 points there, 1 on normal and hard.
if be:SYSgetDifficulty() == 2 then
    local_0 = 2
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
-- Groups 13 to 15 are those that box groups 22 to 24 bring. Their living enemies vanish and count as still to come.
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-13")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-14")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-15")
be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-19")
-- Group 16 starts one frame later, after the others have been told to go.
be:sd("GENERATER", nil, -1, "START", "GENE-16", 1)
