-- gbox02.lua
-- Runs when box group 2, a single box, is finished and sets flag 184. The stage's start script puts this box in place
-- only while the flag is off, so it does not stand there again on a later visit.
be:FLGset(184, 1)
