-- gbox19.lua
-- Runs when box group 19 is finished and sets flag 201, so that the stage's start script does not bring these boxes
-- back on the next visit.
be:FLGset(201, 1)
