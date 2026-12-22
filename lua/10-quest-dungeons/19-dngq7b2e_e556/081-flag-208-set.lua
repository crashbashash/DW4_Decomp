-- gbox21.lua
-- When box group 21 is finished, sets flag 208, adds 5 to the quest's counter 3 and shows the new count on the
-- screen.
be:FLGset(208, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
