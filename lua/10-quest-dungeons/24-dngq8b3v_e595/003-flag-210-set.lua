-- gbox02.lua
-- When box group 2 is finished, sets flag 210, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(210, 1)
