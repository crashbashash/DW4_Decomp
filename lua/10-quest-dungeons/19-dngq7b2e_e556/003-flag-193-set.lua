-- gbox06.lua
-- When box group 6 is finished, sets flag 193, adds 2 to counter 3 on difficulty 0 or 1 on any other, and shows the
-- new count in the quest's number on the screen.
be:FLGset(193, 1)
local local_0
if be:SYSgetDifficulty() == 0 then
    local_0 = 2
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
