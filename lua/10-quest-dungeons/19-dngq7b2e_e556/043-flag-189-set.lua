-- gbox02.lua
-- When box group 2 is finished, sets flag 189, adds 5 to the quest's count (counter 3) and updates the number on the
-- screen.
be:FLGset(189, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
