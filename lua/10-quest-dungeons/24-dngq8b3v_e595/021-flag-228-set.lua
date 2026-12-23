-- gbox20.lua
-- When box group 20 is finished, sets flag 228, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(228, 1)
