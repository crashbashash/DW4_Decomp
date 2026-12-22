-- gbox52.lua
-- When box group 52 is finished, sets flag 239. It adds 0 to the quest's counter 3, so the number shown on the screen
-- is sent again but does not rise.
be:FLGset(239, 1)
local local_0 = 0
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
