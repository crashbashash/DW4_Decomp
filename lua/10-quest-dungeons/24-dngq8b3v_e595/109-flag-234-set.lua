-- gbox26.lua
-- Runs when box group 26 is finished and sets flag 234, so that this box does not come again: the stage's start
-- script starts the group only while the flag is off.
be:FLGset(234, 1)
