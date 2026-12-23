-- gbox18.lua
-- When box group 18 is finished, sets flag 226, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(226, 1)
