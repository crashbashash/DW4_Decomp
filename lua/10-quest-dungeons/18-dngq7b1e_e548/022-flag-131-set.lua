-- gbox18.lua
-- When box group 18 is finished, sets flag 131, adds 5 to counter 3 and shows the new total in the quest number on
-- the screen.
be:FLGset(131, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
