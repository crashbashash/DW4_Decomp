-- gbox17.lua
-- When box group 17 is finished, adds 1 to the quest's points (counter 3), or nothing on very hard, and shows the sum
-- on the screen. When the boss Tonogeko dies, these points decide which box groups come. Sets flag 204, so that
-- start.lua does not place this box again.
be:FLGset(204, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 0
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
