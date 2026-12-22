-- gbox07.lua
-- When box group 7 is finished, adds 2 on the lowest difficulty or 1 on the others to counter 3 and updates the
-- number on the screen. Sets flag 194, so that the boxes do not come again.
be:FLGset(194, 1)
local local_0
if be:SYSgetDifficulty() == 0 then
    local_0 = 2
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
