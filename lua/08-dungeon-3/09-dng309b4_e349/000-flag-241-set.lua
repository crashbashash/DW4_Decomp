-- gbox07.lua
-- Runs when box group 7 (GBOX-07, one box with something in it) is finished and sets flag 241. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(241, 1)
