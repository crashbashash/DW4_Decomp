-- gbox22.lua
-- When box group 22 is finished, adds 1 to the quest's points (counter 3) on difficulty 2 (very hard), otherwise 5,
-- and shows the new total on the screen. Box group 21 does it the other way round. Sets flag 135 (box group 22
-- finished): start.lua places the group only while it is off, so this box does not come again.
be:FLGset(135, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 1
else
    local_0 = 5
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
