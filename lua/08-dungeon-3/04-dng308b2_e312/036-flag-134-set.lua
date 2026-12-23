-- gbox07.lua
-- Runs when box group 7 is finished and sets flag 134. start.lua starts this group only while the flag is off, so
-- this box is not put into the stage again on later visits.
be:FLGset(134, 1)
