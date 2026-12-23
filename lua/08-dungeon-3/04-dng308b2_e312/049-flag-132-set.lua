-- gbox05.lua
-- Runs when box group 5 is finished and sets flag 132. start.lua starts this group only while the flag is off, so
-- this box is not put into the stage again on later visits.
be:FLGset(132, 1)
