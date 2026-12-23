-- gbox29.lua
-- When box group 29 is finished, takes 5 away from the quest's points (counter 3), a penalty where most box groups
-- add points, and shows the new total in the quest number on the screen. Sets flag 142, so that the stage's start
-- does not put this box there again.
be:FLGset(142, 1)
local local_0 = -5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
