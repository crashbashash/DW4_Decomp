-- gbox56.lua
-- When box group 56 is finished, adds 1 to counter 3, the quest's points, and shows the new count in the number on
-- the screen. When the boss Tonogeko dies, this count decides which box groups appear. Also sets flag 243 (group 56
-- finished), which start.lua asks for.
be:FLGset(243, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
