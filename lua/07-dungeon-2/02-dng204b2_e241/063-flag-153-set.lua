-- gbox07.lua
-- Runs when box group 7 (GBOX-07) is finished and sets flag 153. The start of the stage places this box only while
-- the flag is off, so it does not stand there again on a later visit.
be:FLGset(153, 1)
