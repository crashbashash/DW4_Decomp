-- gbox33.lua
-- When box group 33 is finished, adds 1 to the quest's points (counter 3) and shows the new total in the quest number
-- on the screen. Sets flag 146 (group 33 finished), which start.lua asks for when the stage is loaded.
be:FLGset(146, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
