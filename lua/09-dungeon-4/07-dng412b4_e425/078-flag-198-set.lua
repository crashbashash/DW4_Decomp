-- gbox15.lua
-- Runs when box group 15, a single box, is finished and sets flag 198. The stage's start script puts this box out
-- only while the flag is off, so it does not stand there again on the next visit.
be:FLGset(198, 1)
