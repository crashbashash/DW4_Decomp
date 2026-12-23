-- gbox02.lua
-- Runs when box group 2 (GBOX-02, one box with something in it) is finished and sets flag 236. The stage's start.lua
-- starts this group only while the flag is off, so the opened box does not stand there again.
be:FLGset(236, 1)
