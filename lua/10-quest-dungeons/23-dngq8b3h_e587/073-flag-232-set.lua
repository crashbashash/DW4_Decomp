-- gbox24.lua
-- Runs when box group 24 (GBOX-H24) is finished and sets flag 232. The stage's start puts this box out only while the
-- flag is off, so it does not stand there again.
be:FLGset(232, 1)
