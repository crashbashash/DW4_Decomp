-- gbox45.lua
-- When box group 45 is finished, sets flag 232, adds 1 to the quest's counter 3 and shows the new count on the
-- screen.
be:FLGset(232, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
