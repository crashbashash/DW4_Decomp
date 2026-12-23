-- gbox04.lua
-- Runs when box group 4, a single box, is finished and sets flag 187. The stage's start script puts this box out only
-- while the flag is off, so it does not stand there again on the next visit.
be:FLGset(187, 1)
