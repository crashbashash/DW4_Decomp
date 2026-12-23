-- gbox50.lua
-- When box group 50 is finished, adds 1 to the quest's points, counter 3, and shows the new number on the screen. The
-- points decide how many box groups come after the boss Tonogeko is beaten. Also sets flag 237, which start.lua asks
-- for when it builds the stage.
be:FLGset(237, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
