-- gbox05.lua
-- Runs when box group 5, a single box, is finished and sets flag 188. The stage's start script puts this box out only
-- while the flag is off, so it does not stand there again on the next visit.
be:FLGset(188, 1)
