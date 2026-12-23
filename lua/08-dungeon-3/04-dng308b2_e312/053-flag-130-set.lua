-- gbox03.lua
-- Runs when box group 3 is finished and sets flag 130. start.lua starts this group only while the flag is off, so
-- this box is not put into the stage again on later visits.
be:FLGset(130, 1)
