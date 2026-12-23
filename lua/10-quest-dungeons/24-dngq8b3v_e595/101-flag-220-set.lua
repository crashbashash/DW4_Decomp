-- gbox12.lua
-- Sets flag 220 when box group 12 is finished, so that this box does not come again: the stage's start script starts
-- the group only while the flag is off.
be:FLGset(220, 1)
