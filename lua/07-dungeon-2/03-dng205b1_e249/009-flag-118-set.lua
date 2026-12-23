-- gbox04.lua
-- Runs when box group 4 is finished and sets flag 118. The stage's start script puts this box out only while that
-- flag is off, so once opened it does not stand there again on a later visit.
be:FLGset(118, 1)
