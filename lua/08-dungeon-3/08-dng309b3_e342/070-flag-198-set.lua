-- gbox16.lua
-- Runs when box group 16 (GBOX-16, one box with something in it) is finished and sets flag 198. The stage's start.lua
-- puts this box in place only while this flag is off, so the opened box does not stand there again on a later visit.
be:FLGset(198, 1)
