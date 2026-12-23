-- gbox13.lua
-- Runs when box group 13 is finished and sets flag 163, so that this box is not put into the stage again the next
-- time it is set up: start.lua starts the group only while the flag is off.
be:FLGset(163, 1)
