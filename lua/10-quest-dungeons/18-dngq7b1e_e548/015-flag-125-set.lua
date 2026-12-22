-- gbox12.lua
-- When box group 12 is finished, sets flag 125, adds 1 to counter 3 and shows the new total in the quest number on
-- the screen.
be:FLGset(125, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
