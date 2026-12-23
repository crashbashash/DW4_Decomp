-- gbox23.lua
-- When box group 23 is finished, adds 5 to the quest's points (counter 3), where most groups give 1, and shows the
-- new total on the screen. Opening it also brings enemies: group 6 starts, on every difficulty. Sets flag 136 (box
-- group 23 finished): start.lua places the group only while it is off, so this box does not come again.
be:FLGset(136, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
be:sd("GENERATER", nil, -1, "START", "GENE-06")
