-- gbox08.lua
-- Runs when box group 8 (GBOX-08, one box with something in it) is finished and sets flag 242. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(242, 1)
