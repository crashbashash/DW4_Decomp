-- gbox05.lua
-- Runs when box group 5 is finished. Sets flag 168, by which the stage's start script does not put this box out again
-- on a later visit.
be:FLGset(168, 1)
