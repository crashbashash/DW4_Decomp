-- gbox01.lua
-- Runs when box group 1 is finished and sets flag 209 (this box is done), so that it does not come again: the stage's
-- start brings the group GBOX-E01 only while the flag is off.
be:FLGset(209, 1)
