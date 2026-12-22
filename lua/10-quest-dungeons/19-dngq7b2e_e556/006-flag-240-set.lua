-- gbox53.lua
-- When box group 53 is finished, sets flag 240, adds 1 to counter 3 and shows the new count in the quest's number on
-- the screen.
be:FLGset(240, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
