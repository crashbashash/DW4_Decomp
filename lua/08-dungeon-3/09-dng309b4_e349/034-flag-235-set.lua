-- gbox01.lua
-- Runs when box group 1 (GBOX-01, one box with something in it) is finished and sets flag 235. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(235, 1)
