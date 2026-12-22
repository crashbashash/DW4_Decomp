-- gbox26.lua
-- When box group 26 is finished, adds 1 to the quest's count (counter 3) and updates the number on the screen. Sets
-- flag 139.
be:FLGset(139, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
