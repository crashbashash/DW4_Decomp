-- gbox28.lua
-- Runs when box group 28 is finished and sets flag 236, so that this box does not come again: the stage's start
-- script starts the group only while the flag is off.
be:FLGset(236, 1)
