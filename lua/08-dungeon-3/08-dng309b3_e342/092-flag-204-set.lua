-- gbox22.lua
-- Runs when box group 22 is finished and sets flag 204, so that the stage's start script does not bring this box back
-- on the next visit.
be:FLGset(204, 1)
