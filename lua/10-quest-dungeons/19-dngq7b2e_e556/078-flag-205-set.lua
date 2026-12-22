-- gbox18.lua
-- When box group 18 is finished, adds 10 on the highest difficulty or 5 on the others to counter 3 and updates the
-- number on the screen. Sets flag 205, so that the boxes do not come again.
be:FLGset(205, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 10
else
    local_0 = 5
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
