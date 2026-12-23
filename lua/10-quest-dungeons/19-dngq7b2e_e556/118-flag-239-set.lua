-- gbox52.lua
-- When box group 52 is finished, sets flag 239 (this group is done), which start.lua asks for when it builds the
-- stage. Adds 0 to counter 3, the quest's points, which most other box groups here raise or lower, so the number on
-- the screen is sent again but stays the same. Why this group is worth nothing is not known.
be:FLGset(239, 1)
local local_0 = 0
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
