-- gbox14.lua
-- When box group 14 is finished, sets flag 201, adds a random number from SYSgetRandom(11) to the quest's count
-- (counter 3) and updates the number on the screen.
be:FLGset(201, 1)
local random = be:SYSgetRandom(11)
be:COUNTERset(3, be:COUNTERget(3) + random)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
