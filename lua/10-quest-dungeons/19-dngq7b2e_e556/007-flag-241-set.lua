-- gbox54.lua
-- When box group 54 is finished, sets flag 241, adds 1 to counter 3 and shows the new count in the quest's number on
-- the screen.
be:FLGset(241, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
