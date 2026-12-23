-- gbox09.lua
-- Runs when box group 9, a single box, is finished, and sets flag 147. The stage's start places this box only while
-- the flag is off, so the opened box does not stand there again when the party comes back.
be:FLGset(147, 1)
