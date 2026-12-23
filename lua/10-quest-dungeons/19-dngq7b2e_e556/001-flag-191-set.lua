-- gbox04.lua
-- Runs when box group 4 is finished. Adds 1 to counter 3, the quest's points, which decide how many box groups come
-- after the boss Tonogeko dies, and shows the new count on the screen. Sets flag 191, so that start.lua does not put
-- this box there again when the stage is loaded anew.
be:FLGset(191, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
