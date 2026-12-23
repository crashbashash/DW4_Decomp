-- gbox20.lua
-- Runs when box group 20 (GBOX-H20) is finished and sets flag 228. The stage's start puts this box out only while the
-- flag is off, so it does not stand there again.
be:FLGset(228, 1)
