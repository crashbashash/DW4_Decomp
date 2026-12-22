-- gbox01.lua
-- Runs when box group 1 is finished: sets flag 107, so that the stage's start script does not put these boxes out
-- again.
be:FLGset(107, 1)
