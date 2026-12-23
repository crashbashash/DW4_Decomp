-- gbox10.lua
-- When box group 10 is finished, sets flag 218 so that this box does not come again: the stage's start brings the
-- group (GBOX-E10) only while the flag is off.
be:FLGset(218, 1)
