-- gbox21.lua
-- When box group 21 is finished, adds 5 to the quest's points (counter 3), more than most groups give, and shows the
-- new sum on the screen. When the boss Tonogeko dies, these points decide which box groups come. Sets flag 208, so
-- that start.lua does not place this box again.
be:FLGset(208, 1)
local local_0 = 5
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
