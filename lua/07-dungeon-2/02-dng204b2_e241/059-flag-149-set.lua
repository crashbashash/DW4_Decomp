-- gbox03.lua
-- Runs when box group 3 (GBOX-03) is finished and sets flag 149. The start of the stage places this box only while
-- the flag is off, so it does not stand there again on a later visit.
be:FLGset(149, 1)
