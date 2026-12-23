-- gbox11.lua
-- Sets flag 219 when box group 11 is finished, so that this box does not come again: the stage's start script starts
-- the group only while the flag is off.
be:FLGset(219, 1)
