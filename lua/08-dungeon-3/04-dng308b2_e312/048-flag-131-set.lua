-- gbox04.lua
-- Runs when box group 4 is finished and sets flag 131. start.lua starts this group only while the flag is off, so
-- this box is not put into the stage again on later visits.
be:FLGset(131, 1)
