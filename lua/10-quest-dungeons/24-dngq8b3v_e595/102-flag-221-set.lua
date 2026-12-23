-- gbox13.lua
-- Sets flag 221 when box group 13 is finished, so that this box does not come again: the stage's start script starts
-- the group only while the flag is off.
be:FLGset(221, 1)
