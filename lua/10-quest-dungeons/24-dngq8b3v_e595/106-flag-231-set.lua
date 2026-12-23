-- gbox23.lua
-- Sets flag 231 when box group 23 is finished, so that this box does not come again: the stage's start script starts
-- the group only while the flag is off.
be:FLGset(231, 1)
