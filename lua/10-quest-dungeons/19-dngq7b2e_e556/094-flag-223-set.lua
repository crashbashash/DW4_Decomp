-- gbox36.lua
-- When box group 36 is finished, changes counter 3, the quest's points, and shows the new count on the screen: 1 more
-- on very hard, 1 less on normal and hard. The points decide which box groups appear after the boss Tonogeko dies.
-- Sets flag 223 (this group is done), which start.lua asks for.
be:FLGset(223, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 1
else
    local_0 = -1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
