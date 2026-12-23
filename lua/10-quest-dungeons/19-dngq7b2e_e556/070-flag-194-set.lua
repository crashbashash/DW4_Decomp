-- gbox07.lua
-- When box group 7 is finished, adds 2 on normal difficulty or 1 on the harder ones to counter 3, the quest's count,
-- and updates the number on the screen. ded_e_tonogeko.lua chooses box groups by that count after the boss. Sets flag
-- 194: start.lua starts box group 7 only while it is off, so this box does not come again.
be:FLGset(194, 1)
local local_0
if be:SYSgetDifficulty() == 0 then
    local_0 = 2
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
