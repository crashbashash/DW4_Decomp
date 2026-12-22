-- gbox21.lua
-- When box group 21 is finished, adds 5 to the quest's count (counter 3) on difficulty 2, otherwise 1, and updates
-- the number on the screen. Sets flag 134.
be:FLGset(134, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 5
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
