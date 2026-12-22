-- gbox37.lua
-- When box group 37 is finished, sets flag 150 so that the group does not come again. It adds 0 to the quest's
-- counter 3, so the number shown on the screen stays the same.
be:FLGset(150, 1)
local local_0 = 0
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
