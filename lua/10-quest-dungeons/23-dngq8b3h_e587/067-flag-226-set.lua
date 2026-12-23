-- gbox18.lua
-- Runs when box group 18 (GBOX-H18) is finished and sets flag 226. The stage's start puts this box out only while the
-- flag is off, so it does not stand there again.
be:FLGset(226, 1)
