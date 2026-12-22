-- gbox31.lua
-- When box group 31 is finished, sets flag 144 and updates the quest number on the screen from counter 3, which stays
-- the same on difficulty 2 and goes up by 5 on any other.
be:FLGset(144, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 0
else
    local_0 = 5
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
