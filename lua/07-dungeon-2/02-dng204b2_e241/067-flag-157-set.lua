-- gbox11.lua
-- Runs when box group 11 (GBOX-11) is finished and sets flag 157. The start of the stage places this box only while
-- the flag is off, so it does not stand there again on a later visit.
be:FLGset(157, 1)
