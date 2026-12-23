-- gbox07.lua
-- When box group 7 is finished, sets flag 215 so that this box does not come again: the stage's start brings the
-- group (GBOX-E07) only while the flag is off.
be:FLGset(215, 1)
