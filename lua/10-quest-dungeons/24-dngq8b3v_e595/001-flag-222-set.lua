-- gbox14.lua
-- When box group 14 is finished, sets flag 222, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(222, 1)
