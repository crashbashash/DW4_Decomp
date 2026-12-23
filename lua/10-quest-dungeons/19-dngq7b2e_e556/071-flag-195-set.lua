-- gbox08.lua
-- When box group 8 is finished, changes the quest's points (counter 3, the number on the screen): 5 more on very
-- hard, but all points lost on normal and hard. When the boss Tonogeko dies, these points decide which reward boxes
-- come. Sets flag 195, so that start.lua does not place this box again.
be:FLGset(195, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 5
else
    local_0 = 0
    be:COUNTERset(3, 0)
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
