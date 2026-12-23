-- gbox15.lua
-- When box group 15 is finished, sets flag 223, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(223, 1)
