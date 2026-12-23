-- gbox07.lua
-- Runs when box group 7 (GBOX-07, one box with something in it) is finished. Sets flag 114; the stage's start script
-- puts this box out only while that flag is off, so it does not come back when the stage is loaded again.
be:FLGset(114, 1)
