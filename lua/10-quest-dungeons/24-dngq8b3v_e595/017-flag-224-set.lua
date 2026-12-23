-- gbox16.lua
-- When box group 16 is finished, sets flag 224, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(224, 1)
