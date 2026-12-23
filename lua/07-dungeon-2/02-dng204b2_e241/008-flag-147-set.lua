-- gbox01.lua
-- Runs when box group 1 is finished and sets flag 147. The start of the stage places this box only while the flag is
-- off, so the opened box does not stand there again when the party comes back.
be:FLGset(147, 1)
