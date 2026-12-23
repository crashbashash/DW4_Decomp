-- gbox21.lua
-- Runs when box group 21 (GBOX-H21) is finished and sets flag 229. The stage's start puts this box out only while the
-- flag is off, so it does not stand there again.
be:FLGset(229, 1)
