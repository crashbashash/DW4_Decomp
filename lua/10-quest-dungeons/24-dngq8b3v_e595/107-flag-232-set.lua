-- gbox24.lua
-- Sets flag 232 when box group 24 is finished, so that this box does not come again: the stage's start script starts
-- the group only while the flag is off.
be:FLGset(232, 1)
