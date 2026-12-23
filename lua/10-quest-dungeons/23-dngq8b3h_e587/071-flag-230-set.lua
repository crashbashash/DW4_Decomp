-- gbox22.lua
-- Runs when box group 22 (GBOX-H22) is finished and sets flag 230. The stage's start puts this box out only while the
-- flag is off, so it does not stand there again.
be:FLGset(230, 1)
