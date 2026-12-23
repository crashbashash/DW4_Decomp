-- gbox10.lua
-- Runs when box group 10 (GBOX-10) is finished and sets flag 156. The start of the stage places this box only while
-- the flag is off, so it does not stand there again on a later visit.
be:FLGset(156, 1)
