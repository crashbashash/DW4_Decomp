-- gbox06.lua
-- Runs when box group 6 (GBOX-06) is finished and sets flag 152. The start of the stage places this box only while
-- the flag is off, so it does not stand there again on a later visit.
be:FLGset(152, 1)
