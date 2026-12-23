-- gbox37.lua
-- When box group 37 is finished, sets flag 150 (group 37 finished), which start.lua asks for when the stage starts.
-- The group is worth 0 of the quest's points (counter 3), so the number shown on the screen stays the same.
be:FLGset(150, 1)
-- The points this group gives. The rest is the same as for the groups that give 1 or 5; why this one gives none is
-- not known.
local local_0 = 0
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
