-- gbox17.lua
-- When box group 17 is finished, adds 1 to counter 3, or nothing on the highest difficulty, and updates the number on
-- the screen. Sets flag 204, so that the boxes do not come again.
be:FLGset(204, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 0
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
