-- gbox15.lua
-- When box group 15 is finished, sets flag 128, adds one to counter 3 and shows the new count in the quest number on
-- the screen.
be:FLGset(128, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
