-- gbox01.lua
-- When box group 1 is finished, sets flag 209, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(209, 1)
