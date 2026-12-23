-- gbox23.lua
-- Runs when box group 23 (GBOX-H23) is finished and sets flag 231. The stage's start puts this box out only while the
-- flag is off, so it does not stand there again.
be:FLGset(231, 1)
