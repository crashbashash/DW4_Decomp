-- gbox13.lua
-- When box group 13 is finished, adds 1 to the quest's points (counter 3) and shows the new total in the quest number
-- on the screen. Sets flag 126 (box group 13 finished): start.lua places the group only while it is off, so this box
-- does not come again. What is in the box is not shown here.
be:FLGset(126, 1)
-- The points this group gives; other box groups of the stage give 5, or take some away.
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
