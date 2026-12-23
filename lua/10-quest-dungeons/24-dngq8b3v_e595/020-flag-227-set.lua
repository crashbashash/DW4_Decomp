-- gbox19.lua
-- When box group 19 is finished, sets flag 227, so that its one box does not come again: the stage's start script
-- starts the group only while the flag is off.
be:FLGset(227, 1)
