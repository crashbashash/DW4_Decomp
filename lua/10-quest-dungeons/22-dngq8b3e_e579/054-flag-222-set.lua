-- gbox14.lua
-- Runs when box group 14 is finished and sets flag 222 (this box is done), so that it does not come again: the
-- stage's start brings the group GBOX-E14 only while the flag is off.
be:FLGset(222, 1)
