-- gbox17.lua
-- When box group 17 is finished, sets flag 225, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(225, 1)
