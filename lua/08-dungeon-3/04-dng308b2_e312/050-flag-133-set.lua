-- gbox06.lua
-- Runs when box group 6 is finished and sets flag 133. start.lua starts this group only while the flag is off, so
-- this box is not put into the stage again on later visits.
be:FLGset(133, 1)
