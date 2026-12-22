-- gbox30.lua
-- When box group 30 is finished, sets flag 143 and updates the quest number on the screen from counter 3, which goes
-- up by 5 on difficulty 2 and stays the same on any other.
be:FLGset(143, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 5
else
    local_0 = 0
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
