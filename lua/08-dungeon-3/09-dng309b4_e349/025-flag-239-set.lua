-- gbox05.lua
-- Runs when box group 5 (GBOX-05, one box with something in it) is finished and sets flag 239. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(239, 1)
