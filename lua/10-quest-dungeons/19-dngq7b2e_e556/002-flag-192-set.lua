-- gbox05.lua
-- Runs when box group 5 is finished. Adds 2 on normal difficulty, 1 on hard and very hard, to counter 3, the quest's
-- points, which decide how many box groups come after the boss Tonogeko dies, and shows the new count. Sets flag 192,
-- so that start.lua does not put this box there again when the stage is loaded anew.
be:FLGset(192, 1)
local local_0
if be:SYSgetDifficulty() == 0 then
    local_0 = 2
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
