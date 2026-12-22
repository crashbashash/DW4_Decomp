-- gbox23.lua
-- When box group 23 is finished, sets flag 210, adds 1 to the quest's counter 3, shows the new count on the screen
-- and makes enemy group 14 come.
be:FLGset(210, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
be:sd("GENERATER", nil, -1, "START", "GENE-14")
