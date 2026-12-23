-- gbox10.lua
-- Runs when box group 10, a single box, is finished, and sets flag 148. The stage's start places this box only while
-- the flag is off, so the opened box does not stand there again when the party comes back.
be:FLGset(148, 1)
