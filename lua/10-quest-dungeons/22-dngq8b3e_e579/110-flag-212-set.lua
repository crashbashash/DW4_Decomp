-- gbox04.lua
-- When box group 4 is finished, sets flag 212 so that this box does not come again: the stage's start brings the
-- group (GBOX-E04) only while the flag is off.
be:FLGset(212, 1)
