-- gbox04.lua
-- When box group 4 is finished, sets flag 212, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(212, 1)
