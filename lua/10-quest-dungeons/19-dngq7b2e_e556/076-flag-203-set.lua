-- gbox16.lua
-- When box group 16 is finished, adds 1 to the quest's points (counter 3) and shows the new sum on the screen. When
-- the boss Tonogeko dies, these points decide which box groups come. Sets flag 203, so that start.lua does not place
-- this box again.
be:FLGset(203, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
