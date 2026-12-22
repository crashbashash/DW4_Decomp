-- gbox16.lua
-- When box group 16 is finished, sets flag 129, adds one to counter 3 and shows the new count in the quest number on
-- the screen.
be:FLGset(129, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
