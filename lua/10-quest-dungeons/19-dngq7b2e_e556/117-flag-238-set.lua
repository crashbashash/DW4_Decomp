-- gbox51.lua
-- When box group 51 is finished, sets flag 238, which start.lua asks for when it builds the stage. This box is worth
-- 0 of the quest's points (counter 3), so the number on the screen is sent again but does not rise. Why it gives
-- nothing is not known.
be:FLGset(238, 1)
local local_0 = 0
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
