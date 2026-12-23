-- gbox25.lua
-- Runs when box group 25 is finished and sets flag 233, so that this box does not come again: the stage's start
-- script starts the group only while the flag is off.
be:FLGset(233, 1)
