-- gbox04.lua
-- Runs when box group 4 is finished, that is when its one box is broken. Sets flag 110, which the stage's start
-- script reads: while it is off, the group is put out; once it is on, this box does not come again.
be:FLGset(110, 1)
