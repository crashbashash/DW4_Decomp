-- gbox05.lua
-- Runs when box group 5, a single box, is finished and sets flag 162. The stage's start script puts this box up only
-- while the flag is off, so once opened it does not stand there again on a later visit. Which box belongs to the
-- group is in the stage's generator files.
be:FLGset(162, 1)
