-- gbox02.lua
-- Runs when box group 2 is finished and sets flag 210 (this box is done), so that it does not come again: the stage's
-- start brings the group GBOX-E02 only while the flag is off.
be:FLGset(210, 1)
