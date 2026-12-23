-- gbox05.lua
-- When box group 5 is finished, sets flag 213 so that this box does not come again: the stage's start brings the
-- group (GBOX-E05) only while the flag is off.
be:FLGset(213, 1)
