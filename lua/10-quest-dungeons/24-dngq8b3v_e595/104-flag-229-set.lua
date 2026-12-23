-- gbox21.lua
-- Sets flag 229 when box group 21 is finished, so that this box does not come again: the stage's start script starts
-- the group only while the flag is off.
be:FLGset(229, 1)
