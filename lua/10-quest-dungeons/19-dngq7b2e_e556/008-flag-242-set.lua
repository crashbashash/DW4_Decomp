-- gbox55.lua
-- When box group 55 is finished, sets flag 242 and puts counter 3 back to 0, so that the quest's number on the screen
-- shows 0 and the count so far is lost.
be:FLGset(242, 1)
local local_0 = 0
be:COUNTERset(3, 0)
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
