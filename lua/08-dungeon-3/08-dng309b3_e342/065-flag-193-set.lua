-- gbox11.lua
-- Runs when box group 11, a single box, is finished and sets flag 193. The stage's start script puts this box in
-- place only while the flag is off, so it does not stand there again on a later visit.
be:FLGset(193, 1)
