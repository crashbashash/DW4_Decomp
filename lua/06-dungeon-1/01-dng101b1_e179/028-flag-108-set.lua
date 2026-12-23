-- gbox02.lua
-- Runs when box group 2 (GBOX-02) is finished and sets flag 108. The stage's start script brings this box only while
-- the flag is off, so once opened it does not stand there again.
be:FLGset(108, 1)
