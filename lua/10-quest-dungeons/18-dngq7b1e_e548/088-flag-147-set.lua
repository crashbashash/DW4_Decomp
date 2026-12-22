-- gbox34.lua
-- When box group 34 is finished, sets flag 147 so that the group does not come again, adds 1 to the quest's counter 3
-- and shows the new number on the screen.
be:FLGset(147, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
