-- gbox03.lua
-- Runs when box group 3 is finished and sets flag 211 (this box is done), so that it does not come again: the stage's
-- start brings the group GBOX-E03 only while the flag is off.
be:FLGset(211, 1)
