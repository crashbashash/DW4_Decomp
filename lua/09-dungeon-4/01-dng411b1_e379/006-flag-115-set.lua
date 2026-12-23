-- gbox09.lua
-- Runs when box group 9 is finished, that is when its one box is broken. Sets flag 115, which the stage's start
-- script reads: while it is off, the group is put out; once it is on, this box does not come again.
be:FLGset(115, 1)
