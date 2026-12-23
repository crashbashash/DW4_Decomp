-- gbox04.lua
-- Runs when box group 4 (GBOX-04, one box with something in it) is finished and sets flag 238. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(238, 1)
