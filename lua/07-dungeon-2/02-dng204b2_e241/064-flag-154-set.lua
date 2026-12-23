-- gbox08.lua
-- Runs when box group 8 (GBOX-08) is finished and sets flag 154. The start of the stage places this box only while
-- the flag is off, so it does not stand there again on a later visit.
be:FLGset(154, 1)
