-- gbox29.lua
-- When box group 29 is finished, sets flag 142, takes 5 away from counter 3 and shows the new total in the quest
-- number on the screen.
be:FLGset(142, 1)
local local_0 = -5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
