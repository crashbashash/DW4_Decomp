-- gbox36.lua
-- When box group 36 is finished, sets flag 223 and changes the quest's counter 3: 1 more on difficulty 2, 1 less on
-- any other. The new count is shown on the screen.
be:FLGset(223, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 1
else
    local_0 = -1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
