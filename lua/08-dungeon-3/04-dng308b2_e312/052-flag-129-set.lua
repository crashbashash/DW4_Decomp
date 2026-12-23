-- gbox02.lua
-- Runs when box group 2 is finished and sets flag 129. start.lua starts this group only while the flag is off, so
-- this box is not put into the stage again on later visits.
be:FLGset(129, 1)
