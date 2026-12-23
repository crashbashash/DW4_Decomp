-- gbox10.lua
-- Runs when box group 10 (GBOX-10, one box with something in it) is finished and sets flag 244. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(244, 1)
