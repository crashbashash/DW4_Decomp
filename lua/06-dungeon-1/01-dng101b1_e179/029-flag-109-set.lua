-- gbox03.lua
-- Runs when box group 3 (GBOX-03) is finished and sets flag 109. The stage's start script brings this box only while
-- the flag is off, so once opened it does not stand there again.
be:FLGset(109, 1)
