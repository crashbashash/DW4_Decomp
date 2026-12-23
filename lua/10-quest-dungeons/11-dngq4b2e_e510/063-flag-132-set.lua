-- gbox02.lua
-- Runs when box group 2 is finished. Sets flag 132, so that this box is not put into the stage again at the next
-- visit: start.lua starts the group GBOX-E02 only while the flag is off. What the box holds is in the stage's
-- generator files, one for each difficulty.
be:FLGset(132, 1)
