-- gbox02.lua
-- Runs when box group 2 (GBOX-02, one box with something in it) is finished. Sets flag 109; the stage's start script
-- puts this box out only while that flag is off, so it does not come back when the stage is loaded again.
be:FLGset(109, 1)
