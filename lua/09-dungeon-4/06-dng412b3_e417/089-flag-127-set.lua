-- gbox02.lua
-- Runs when box group 2 is finished, that is, when its one box is broken. Sets flag 127 (box group 2 finished): the
-- stage's setup in start.lua starts the group only while it is off, so this box does not stand there again on the
-- next visit.
be:FLGset(127, 1)
