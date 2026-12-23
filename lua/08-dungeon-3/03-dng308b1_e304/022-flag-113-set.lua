-- gbox06.lua
-- Runs when box group 6 (GBOX-06, one box with something in it) is finished. Sets flag 113; the stage's start script
-- puts this box out only while that flag is off, so it does not come back when the stage is loaded again.
be:FLGset(113, 1)
