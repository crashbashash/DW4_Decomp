-- gbox22.lua
-- Sets flag 230 when box group 22 is finished, so that this box does not come again: the stage's start script starts
-- the group only while the flag is off.
be:FLGset(230, 1)
