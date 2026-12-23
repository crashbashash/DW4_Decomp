-- gbox21.lua
-- When box group 21 is finished, adds 5 to the quest's points (counter 3) on difficulty 2 (very hard), otherwise 1,
-- and shows the new total on the screen. Box group 22 does it the other way round. Sets flag 134 (box group 21
-- finished): start.lua places the group only while it is off, so this box does not come again.
be:FLGset(134, 1)
local local_0
if be:SYSgetDifficulty() == 2 then
    local_0 = 5
else
    local_0 = 1
end
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
