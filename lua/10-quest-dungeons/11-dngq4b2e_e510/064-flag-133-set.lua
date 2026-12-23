-- gbox03.lua
-- Runs when box group 3 is finished. Sets flag 133, so that this box is not put into the stage again at the next
-- visit: start.lua starts the group GBOX-E03 only while the flag is off. What the box holds is in the stage's
-- generator files, one for each difficulty.
be:FLGset(133, 1)
