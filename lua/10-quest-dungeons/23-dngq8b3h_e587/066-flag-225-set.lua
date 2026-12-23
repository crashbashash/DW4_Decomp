-- gbox17.lua
-- Runs when box group 17 (GBOX-H17) is finished and sets flag 225. The stage's start puts this box out only while the
-- flag is off, so it does not stand there again.
be:FLGset(225, 1)
