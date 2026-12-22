-- gbox38.lua
-- When box group 38 is finished, sets flag 151 so that the group does not come again, takes 1 away from the quest's
-- counter 3 and shows the new number on the screen.
be:FLGset(151, 1)
local local_0 = -1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
