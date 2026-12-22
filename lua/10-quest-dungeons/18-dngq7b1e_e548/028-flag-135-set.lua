-- gbox22.lua
-- When box group 22 is finished, adds 1 to the quest's count (counter 3) on difficulty 2, otherwise 5, and updates
-- the number on the screen. Sets flag 135.
be:FLGset(135, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 1
else
    local_0 = 5
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
