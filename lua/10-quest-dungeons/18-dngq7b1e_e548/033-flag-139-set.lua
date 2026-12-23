-- gbox26.lua
-- When box group 26 is finished, adds 1 to the quest's points (counter 3) and updates the number on the screen. Other
-- box groups of the stage give 1 or 5 points, and a few take some away. Sets flag 139 (group 26 finished): start.lua
-- puts the group up only while it is off, so this box does not stand there again.
be:FLGset(139, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
