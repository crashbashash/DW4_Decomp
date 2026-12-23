-- gbox19.lua
-- Runs when box group 19 (GBOX-H19) is finished and sets flag 227. The stage's start puts this box out only while the
-- flag is off, so it does not stand there again.
be:FLGset(227, 1)
