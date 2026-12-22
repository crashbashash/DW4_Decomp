-- gbox21.lua
-- Runs when box group 21 is finished and sets flag 203, so that the stage's start script does not bring these boxes
-- back on the next visit.
be:FLGset(203, 1)
