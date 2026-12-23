-- gbox03.lua
-- Runs when box group 3 (GBOX-03, one box with something in it) is finished. Sets flag 110; the stage's start script
-- puts this box out only while that flag is off, so it does not come back when the stage is loaded again.
be:FLGset(110, 1)
