-- gbox17.lua
-- When box group 17 is finished, adds 1 to the quest's points (counter 3) and shows the new total on the screen. Sets
-- flag 130 (box group 17 finished): start.lua places the group only while it is off, so this box does not come again.
-- What is in it is not shown here.
be:FLGset(130, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
