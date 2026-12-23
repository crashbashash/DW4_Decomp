-- gbox18.lua
-- When box group 18 is finished, adds 5 to the quest's points (counter 3), or 10 on very hard, and shows the new sum
-- on the screen. When the boss Tonogeko dies, these points decide which box groups come. Sets flag 205, so that
-- start.lua does not place this box again.
be:FLGset(205, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 10
else
    local_0 = 5
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
