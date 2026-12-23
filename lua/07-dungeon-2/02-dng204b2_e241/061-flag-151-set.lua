-- gbox05.lua
-- Runs when box group 5 (GBOX-05) is finished and sets flag 151. The start of the stage places this box only while
-- the flag is off, so it does not stand there again on a later visit.
be:FLGset(151, 1)
