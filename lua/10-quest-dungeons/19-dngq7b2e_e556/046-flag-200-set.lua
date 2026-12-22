-- gbox13.lua
-- When box group 13 is finished, sets flag 200, adds 1 to the quest's count (counter 3), or nothing on hard
-- difficulty, and updates the number on the screen.
be:FLGset(200, 1)
local local_0
if be:SYSgetDifficulty() == 1 then
    local_0 = 0
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
