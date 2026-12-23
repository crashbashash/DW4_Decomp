-- gbox15.lua
-- Runs when box group 15 is finished and sets flag 165, so that this box is not put into the stage again the next
-- time it is set up: start.lua starts the group only while the flag is off.
be:FLGset(165, 1)
