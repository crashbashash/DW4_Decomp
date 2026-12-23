-- gbox01.lua
-- Runs when box group 1 (GBOX-01, one box with something in it) is finished. Sets flag 108; the stage's start script
-- puts this box out only while that flag is off, so it does not come back when the stage is loaded again.
be:FLGset(108, 1)
