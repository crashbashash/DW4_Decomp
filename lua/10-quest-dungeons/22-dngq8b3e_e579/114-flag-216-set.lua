-- gbox08.lua
-- When box group 8 is finished, sets flag 216 so that this box does not come again: the stage's start brings the
-- group (GBOX-E08) only while the flag is off.
be:FLGset(216, 1)
