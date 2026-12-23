-- gbox23.lua
-- When box group 23 is finished, adds 1 to the quest's points (counter 3), which decide the box groups that come when
-- the boss Tonogeko dies, and shows the new sum. Opening this box also brings enemy group 14. Sets flag 210, so that
-- start.lua does not place this box again.
be:FLGset(210, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
be:sd("GENERATER", nil, -1, "START", "GENE-14")
