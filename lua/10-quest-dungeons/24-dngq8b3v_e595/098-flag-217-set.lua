-- gbox09.lua
-- Sets flag 217 when box group 9 is finished, so that this box does not come again: the stage's start script starts
-- the group only while the flag is off.
be:FLGset(217, 1)
