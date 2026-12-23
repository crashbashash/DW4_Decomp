-- gbox03.lua
-- Runs when box group 3 (GBOX-03, one box with something in it) is finished and sets flag 237. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(237, 1)
