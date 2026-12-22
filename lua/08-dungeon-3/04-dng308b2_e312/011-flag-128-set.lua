-- gbox01.lua
-- Runs when box group 1 is finished and sets flag 128, so that these boxes are not put into the stage again on later
-- visits.
be:FLGset(128, 1)
