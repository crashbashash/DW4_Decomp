-- gbox12.lua
-- Runs when box group 12 is finished. Sets flag 175, by which the stage's start script does not put this box out
-- again on a later visit.
be:FLGset(175, 1)
