-- gbox46.lua
-- When box group 46 is finished, sets flag 233, adds 1 to the quest's counter 3 and shows the new count on the
-- screen.
be:FLGset(233, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
