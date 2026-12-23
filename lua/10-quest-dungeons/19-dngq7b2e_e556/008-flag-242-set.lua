-- gbox55.lua
-- When box group 55 is finished, puts counter 3, the quest's points, back to 0 and shows that on the screen: all
-- points so far are lost. The count decides which box groups appear when the boss Tonogeko dies. Also sets flag 242
-- (group 55 finished), which start.lua asks for.
be:FLGset(242, 1)
local local_0 = 0
be:COUNTERset(3, 0)
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
