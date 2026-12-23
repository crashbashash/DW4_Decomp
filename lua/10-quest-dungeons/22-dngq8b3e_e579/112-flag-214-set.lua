-- gbox06.lua
-- When box group 6 is finished, sets flag 214 so that this box does not come again: the stage's start brings the
-- group (GBOX-E06) only while the flag is off.
be:FLGset(214, 1)
