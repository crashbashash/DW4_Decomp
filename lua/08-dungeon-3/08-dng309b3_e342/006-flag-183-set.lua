-- gbox01.lua
-- Runs when box group 1 of this stage, a single box, is finished and sets flag 183. The stage's start script puts
-- this box in place only while the flag is off, so it does not stand there again on the next visit; nothing else in
-- the stage changes.
be:FLGset(183, 1)
