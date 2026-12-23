-- gbox08.lua
-- Runs when box group 8 is finished and sets flag 122. The stage's start script puts this box out only while that
-- flag is off, so once opened it does not stand there again on a later visit.
be:FLGset(122, 1)
