-- gbox23.lua
-- Runs when box group 23 is finished and sets flag 205, so that the stage's start script does not bring these boxes
-- back on the next visit.
be:FLGset(205, 1)
