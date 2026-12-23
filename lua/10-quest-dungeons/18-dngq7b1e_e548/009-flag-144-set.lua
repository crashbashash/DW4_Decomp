-- gbox31.lua
-- When box group 31 is finished, adds 5 to the quest's points (counter 3) on normal and hard and nothing on
-- difficulty 2 (very hard), the reverse of group 30, and shows the total on the screen. Sets flag 144, so that the
-- stage's start does not put this box there again.
be:FLGset(144, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 0
else
    local_0 = 5
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
