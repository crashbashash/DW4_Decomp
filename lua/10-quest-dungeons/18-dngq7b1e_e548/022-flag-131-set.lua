-- gbox18.lua
-- When box group 18 is finished, adds 5 to the quest's points (counter 3), where most box groups of the stage give 1,
-- and shows the new total on the screen. Sets flag 131 (box group 18 finished): start.lua places the group only while
-- it is off, so this box does not come again. Why it gives more is not known.
be:FLGset(131, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
