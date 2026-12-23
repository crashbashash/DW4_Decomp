-- gbox01.lua
-- Runs when box group 1 is finished and sets flag 209. The stage's start puts this box (GBOX-H01) out only while the
-- flag is off, so it does not stand there again.
be:FLGset(209, 1)
