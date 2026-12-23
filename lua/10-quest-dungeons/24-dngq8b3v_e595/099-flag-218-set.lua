-- gbox10.lua
-- Sets flag 218 when box group 10 is finished, so that this box does not come again: the stage's start script starts
-- the group only while the flag is off.
be:FLGset(218, 1)
