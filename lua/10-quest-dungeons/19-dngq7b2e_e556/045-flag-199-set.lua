-- gbox12.lua
-- When box group 12 is finished, sets flag 199, adds 1 to the quest's count (counter 3) and updates the number on the
-- screen.
be:FLGset(199, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
