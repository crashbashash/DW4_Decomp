-- gbox08.lua
-- When box group 8 is finished, adds 5 to counter 3 on the highest difficulty but resets it to 0 on the others, and
-- updates the number on the screen. Sets flag 195, so that the boxes do not come again.
be:FLGset(195, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 5
else
    local_0 = 0
    be:COUNTERset(3, 0)
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
