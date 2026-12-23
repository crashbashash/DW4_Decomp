-- gbox01.lua
-- Runs when box group 1 is finished. Sets flag 164, by which the stage's start script does not put this box out again
-- on a later visit.
be:FLGset(164, 1)
