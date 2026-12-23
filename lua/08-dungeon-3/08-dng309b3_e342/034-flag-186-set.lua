-- gbox04.lua
-- Runs when box group 4, a single box, is finished and sets flag 186. The stage's start script puts this box in place
-- only while the flag is off, so it does not stand there again on a later visit.
be:FLGset(186, 1)
