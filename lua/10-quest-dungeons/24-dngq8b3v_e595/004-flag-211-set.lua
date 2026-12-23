-- gbox03.lua
-- When box group 3 is finished, sets flag 211, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(211, 1)
