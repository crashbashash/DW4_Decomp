-- gbox04.lua
-- Runs when box group 4 (GBOX-04) is finished and sets flag 150. The start of the stage places this box only while
-- the flag is off, so it does not stand there again on a later visit.
be:FLGset(150, 1)
