-- gbox04.lua
-- Runs when box group 4 is finished. Adds 1 to counter 3, the quest's count, and shows the new total in the quest
-- number on the screen. Flag 117 records that the group is done: start.lua sets this box up only while it is off, so
-- it does not stand there again.
be:FLGset(117, 1)
local local_0 = 1
be:COUNTERset(3, be:COUNTERget(3) + local_0)
be:sd("NUMBERCTRL", "questnm1", 0, "SETVALUE", "I<" .. be:COUNTERget(3) .. ">")
