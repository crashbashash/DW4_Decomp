-- gbox41.lua
-- When box group 41 is finished, takes 1 off counter 3, the quest's points, and shows the new count on the screen.
-- The points decide which box groups appear after the boss Tonogeko dies, so this group is a loss. Sets flag 228
-- (this group is done), which start.lua asks for.
be:FLGset(228, 1)
local local_0 = -1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
