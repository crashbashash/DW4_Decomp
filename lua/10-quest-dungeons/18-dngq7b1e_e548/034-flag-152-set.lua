-- gbox39.lua
-- When box group 39 is finished, adds 1 to the quest's points (counter 3) and updates the number on the screen. Other
-- box groups of the stage give 1 or 5 points, and a few take some away. Sets flag 152 (group 39 finished), which
-- start.lua asks for.
be:FLGset(152, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
