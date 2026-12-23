-- gbox24.lua
-- When box group 24 is finished, adds 1 to counter 3, the quest's points, which decide the box groups that appear
-- after the boss Tonogeko dies, and shows the new count. Opening it also brings enemy group 15. Sets flag 211, so
-- that start.lua does not place this box again when the stage is loaded anew.
be:FLGset(211, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
be:sd("GENERATER", nil, -1, "START", "GENE-15")
