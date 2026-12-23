-- gbox02.lua
-- Runs when box group 2 is finished. Sets flag 165, by which the stage's start script does not put this box out again
-- on a later visit.
be:FLGset(165, 1)
