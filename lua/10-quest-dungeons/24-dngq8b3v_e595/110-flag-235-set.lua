-- gbox27.lua
-- Runs when box group 27 is finished and sets flag 235, so that this box does not come again: the stage's start
-- script starts the group only while the flag is off.
be:FLGset(235, 1)
