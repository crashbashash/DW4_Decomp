-- gbox09.lua
-- Runs when box group 9 (GBOX-09, one box with something in it) is finished and sets flag 243. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(243, 1)
