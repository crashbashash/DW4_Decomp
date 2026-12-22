-- gbox23.lua
-- When box group 23 is finished, adds 5 to the quest's count (counter 3), updates the number on the screen and starts
-- enemy group 6. Sets flag 136.
be:FLGset(136, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
be:sd("GENERATER", nil, -1, "START", "GENE-06")
