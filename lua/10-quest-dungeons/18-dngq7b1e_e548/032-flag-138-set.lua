-- gbox25.lua
-- When box group 25 is finished, adds 1 to the quest's points (counter 3) and shows the new total on the screen. Sets
-- flag 138 (box group 25 finished): start.lua places the group only while it is off, so this box does not come again.
-- What is in it is not shown here.
be:FLGset(138, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
