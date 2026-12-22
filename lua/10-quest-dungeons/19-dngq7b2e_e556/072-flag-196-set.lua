-- gbox09.lua
-- When box group 9 is finished, adds 1 to counter 3 and updates the number on the screen. Sets flag 196, so that the
-- boxes do not come again.
be:FLGset(196, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
