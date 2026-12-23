-- gbox17.lua
-- Runs when box group 17 is finished, that is, when its only box, with something in it, is broken. Sets flag 142 (box
-- group 17 finished): the stage's setup in start.lua starts the group only while it is off, so this box does not
-- stand there again on the next visit.
be:FLGset(142, 1)
