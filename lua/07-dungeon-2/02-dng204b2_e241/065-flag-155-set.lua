-- gbox09.lua
-- Runs when box group 9 (GBOX-09) is finished and sets flag 155. The start of the stage places this box only while
-- the flag is off, so it does not stand there again on a later visit.
be:FLGset(155, 1)
