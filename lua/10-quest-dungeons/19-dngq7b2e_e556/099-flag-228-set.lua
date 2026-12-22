-- gbox41.lua
-- When box group 41 is finished, sets flag 228, takes 1 off the quest's counter 3 and shows the new count on the
-- screen.
be:FLGset(228, 1)
local local_0 = -1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
