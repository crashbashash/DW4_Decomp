-- gbox01.lua
-- Runs when box group 1 (GBOX-01) is finished and sets flag 107. The stage's start script brings this box only while
-- the flag is off, so once opened it does not stand there again.
be:FLGset(107, 1)
