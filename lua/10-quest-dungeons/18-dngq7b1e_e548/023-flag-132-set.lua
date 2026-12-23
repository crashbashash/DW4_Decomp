-- gbox19.lua
-- When box group 19 is finished, adds 5 to the quest's points (counter 3), where most groups give 1, and shows the
-- new total. Sets flag 132 (box group 19 finished): start.lua places the group only while it is off, so it does not
-- come again. On difficulty 2 (very hard) opening it also brings enemies: group 10 is taken away, its living ones
-- too, and group 11 starts.
be:FLGset(132, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
if be:SYSgetDifficulty() == 2 then
    be:sd("GENERATER", nil, -1, "STOPREVERS", "GENE-10")
    be:sd("GENERATER", nil, -1, "START", "GENE-11", 1)
end
