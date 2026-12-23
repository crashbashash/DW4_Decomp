-- gbox38.lua
-- When box group 38 is finished, takes 1 away from the quest's points (counter 3), a penalty where most box groups
-- add points, and shows the new total in the quest number on the screen. Sets flag 151 (group 38 finished), which
-- start.lua asks for when the stage starts.
be:FLGset(151, 1)
-- The points this group gives, here a loss. Group 29 takes 5 away; why these groups cost points is not known.
local local_0 = -1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
