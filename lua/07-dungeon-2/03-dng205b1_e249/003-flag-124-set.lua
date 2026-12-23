-- gbox10.lua
-- Runs when box group 10 is finished and sets flag 124. The stage's start script puts this box out only while that
-- flag is off, so once opened it does not stand there again on a later visit.
be:FLGset(124, 1)
